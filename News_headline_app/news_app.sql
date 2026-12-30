CREATE DATABASE IF NOT EXISTS news_app;
USE news_app;

CREATE TABLE IF NOT EXISTS news (
    news_id INT AUTO_INCREMENT PRIMARY KEY,
    headline VARCHAR(255) NOT NULL,
    interest VARCHAR(100) NOT NULL,
    category VARCHAR(100) NOT NULL,
    details TEXT NOT NULL,
    reported_by VARCHAR(100) NOT NULL,
    reported_date DATE NOT NULL,
    published_date DATE NOT NULL
);

INSERT INTO news (headline, interest, category, details, reported_by, reported_date, published_date)
VALUES
('India Wins Final Thriller', 'Cricket', 'Sports', 'India chased down the target in the last over with 2 wickets in hand.', 'Rahul Sharma', '2026-12-18', '2026-12-19'),
('AI Chip Launches in Mumbai', 'Technology', 'Business', 'A new low-power AI processor was unveiled at the tech summit today.', 'Priya Nair', '2026-12-18', '2026-12-19'),
('Monsoon Prep Begins Early', 'Weather', 'National', 'Civic officials announced early drainage checks across major cities.', 'Amit Verma', '2026-12-17', '2026-12-18');