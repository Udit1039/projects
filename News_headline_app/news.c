#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#define HOST "localhost"
#define USER "root"
#define PASS "1039"
#define DB   "news_app"
#define PORT 3306

MYSQL *conn;

void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin)) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void displayQueryResults(const char *query) {
    if (mysql_query(conn, query)) {
        printf("\n[Error] Query failed: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) {
        printf("\n[Error] Could not retrieve results: %s\n", mysql_error(conn));
        return;
    }

    int num_rows = (int)mysql_num_rows(res);
    if (num_rows == 0) {
        printf("\nNo news articles found matching your search.\n");
        mysql_free_result(res);
        return;
    }

    MYSQL_ROW row;
    printf("\n====================================================================\n");
    printf("                     THE DAILY TIMES - EDITION                      \n");
    printf("====================================================================\n");

    while ((row = mysql_fetch_row(res))) {
        printf("\n[%s] %s\n", row[3], row[1]);
        printf("--------------------------------------------------------------------\n");
        printf("ID: %s | Interest: %s | Reported By: %s\n", row[0], row[2], row[5]);
        printf("Reported: %s | Published: %s\n", row[6], row[7]);
        printf("\n%s\n", row[4]);
        printf("====================================================================\n");
    }

    printf("Total articles displayed: %d\n", num_rows);
    mysql_free_result(res);
}

void searchByHeadline() {
    char keyword[150], query[512];
    printf("\nEnter headline keyword: ");
    readLine(keyword, sizeof(keyword));
    snprintf(query, sizeof(query),
             "SELECT news_id, headline, interest, category, details, reported_by, reported_date, published_date "
             "FROM news WHERE headline LIKE '%%%s%%' ORDER BY published_date DESC", keyword);
    displayQueryResults(query);
}

void searchByCategory() {
    char category[100], query[512];
    printf("\nEnter category (e.g., Sports, Business, National): ");
    readLine(category, sizeof(category));
    snprintf(query, sizeof(query),
             "SELECT news_id, headline, interest, category, details, reported_by, reported_date, published_date "
             "FROM news WHERE category LIKE '%%%s%%' ORDER BY published_date DESC", category);
    displayQueryResults(query);
}

void searchByInterest() {
    char interest[100], query[512];
    printf("\nEnter interest (e.g., Cricket, Technology): ");
    readLine(interest, sizeof(interest));
    snprintf(query, sizeof(query),
             "SELECT news_id, headline, interest, category, details, reported_by, reported_date, published_date "
             "FROM news WHERE interest LIKE '%%%s%%' ORDER BY published_date DESC", interest);
    displayQueryResults(query);
}

void searchByDate() {
    char date[20], query[512];
    printf("\nEnter published date (YYYY-MM-DD): ");
    readLine(date, sizeof(date));
    snprintf(query, sizeof(query),
             "SELECT news_id, headline, interest, category, details, reported_by, reported_date, published_date "
             "FROM news WHERE published_date = '%s'", date);
    displayQueryResults(query);
}

void viewAllNews() {
    displayQueryResults(
        "SELECT news_id, headline, interest, category, details, reported_by, reported_date, published_date "
        "FROM news ORDER BY published_date DESC, news_id DESC"
    );
}

void addNews() {
    char headline[255], interest[100], category[100], details[1000];
    char reported_by[100], reported_date[20], published_date[20];
    char query[2500];

    printf("\n--- Add New Article ---\n");
    printf("Headline: "); readLine(headline, sizeof(headline));
    printf("Interest: "); readLine(interest, sizeof(interest));
    printf("Category: "); readLine(category, sizeof(category));
    printf("Details: "); readLine(details, sizeof(details));
    printf("Reported By: "); readLine(reported_by, sizeof(reported_by));
    printf("Reported Date (YYYY-MM-DD): "); readLine(reported_date, sizeof(reported_date));
    printf("Published Date (YYYY-MM-DD): "); readLine(published_date, sizeof(published_date));

    snprintf(query, sizeof(query),
             "INSERT INTO news (headline, interest, category, details, reported_by, reported_date, published_date) "
             "VALUES ('%s', '%s', '%s', '%s', '%s', '%s', '%s')",
             headline, interest, category, details, reported_by, reported_date, published_date);

    if (mysql_query(conn, query)) {
        printf("\n[Error] Failed to add news: %s\n", mysql_error(conn));
    } else {
        printf("\n[Success] News article added!\n");
    }
}

void updateNews() {
    int id;
    char headline[255], category[100], interest[100], details[1000];
    char query[2200];

    printf("\nEnter News ID to update: ");
    if (scanf("%d", &id) != 1) {
        clearInput();
        printf("Invalid ID.\n");
        return;
    }
    clearInput();

    printf("New Headline: "); readLine(headline, sizeof(headline));
    printf("New Category: "); readLine(category, sizeof(category));
    printf("New Interest: "); readLine(interest, sizeof(interest));
    printf("New Details: "); readLine(details, sizeof(details));

    snprintf(query, sizeof(query),
             "UPDATE news SET headline='%s', category='%s', interest='%s', details='%s' WHERE news_id=%d",
             headline, category, interest, details, id);

    if (mysql_query(conn, query)) {
        printf("\n[Error] Failed to update news: %s\n", mysql_error(conn));
    } else if (mysql_affected_rows(conn) == 0) {
        printf("\nNo article found with ID %d.\n", id);
    } else {
        printf("\n[Success] News article updated!\n");
    }
}

void deleteNews() {
    int id;
    char query[256];

    printf("\nEnter News ID to delete: ");
    if (scanf("%d", &id) != 1) {
        clearInput();
        printf("Invalid ID.\n");
        return;
    }
    clearInput();

    snprintf(query, sizeof(query), "DELETE FROM news WHERE news_id=%d", id);

    if (mysql_query(conn, query)) {
        printf("\n[Error] Failed to delete news: %s\n", mysql_error(conn));
    } else if (mysql_affected_rows(conn) == 0) {
        printf("\nNo article found with ID %d.\n", id);
    } else {
        printf("\n[Success] News article deleted!\n");
    }
}

void adminMenu() {
    int choice;
    while (1) {
        printf("\n--- ADMIN PANEL (CRUD) ---\n");
        printf("1. Add News (Create)\n");
        printf("2. View All News (Read)\n");
        printf("3. Update News (Update)\n");
        printf("4. Delete News (Delete)\n");
        printf("5. Back to Main Menu\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { clearInput(); continue; }
        clearInput();

        switch (choice) {
            case 1: addNews(); break;
            case 2: viewAllNews(); break;
            case 3: updateNews(); break;
            case 4: deleteNews(); break;
            case 5: return;
            default: printf("Invalid choice.\n");
        }
    }
}

void userMenu() {
    int choice;
    while (1) {
        printf("\n--- READER / USER MENU ---\n");
        printf("1. View All Headlines & News\n");
        printf("2. Search by Headline\n");
        printf("3. Search by Category\n");
        printf("4. Search by Interest\n");
        printf("5. View News by Published Date\n");
        printf("6. Back to Main Menu\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { clearInput(); continue; }
        clearInput();

        switch (choice) {
            case 1: viewAllNews(); break;
            case 2: searchByHeadline(); break;
            case 3: searchByCategory(); break;
            case 4: searchByInterest(); break;
            case 5: searchByDate(); break;
            case 6: return;
            default: printf("Invalid choice.\n");
        }
    }
}

int main() {
    conn = mysql_init(NULL);
    if (!conn) {
        printf("mysql_init() failed.\n");
        return 1;
    }

    if (!mysql_real_connect(conn, HOST, USER, PASS, DB, PORT, NULL, 0)) {
        printf("Database connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }

    int choice;
    while (1) {
        printf("\n====================================\n");
        printf("      NEWS HEADLINES APP (C+SQL)    \n");
        printf("====================================\n");
        printf("1. Reader / User Portal\n");
        printf("2. Admin Portal (CRUD)\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { clearInput(); continue; }
        clearInput();

        switch (choice) {
            case 1: userMenu(); break;
            case 2: adminMenu(); break;
            case 3:
                mysql_close(conn);
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
}