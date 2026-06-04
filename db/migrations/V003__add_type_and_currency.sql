ALTER TABLE transactions ADD COLUMN transaction_type TEXT NOT NULL DEFAULT 'BUY';
ALTER TABLE transactions ADD COLUMN currency         TEXT NOT NULL DEFAULT 'USD';

