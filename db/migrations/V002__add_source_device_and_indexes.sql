ALTER TABLE transactions ADD COLUMN source_device TEXT NOT NULL DEFAULT 'local';
CREATE INDEX IF NOT EXISTS idx_transactions_trade_date ON transactions(trade_date);
CREATE INDEX IF NOT EXISTS idx_transactions_symbol     ON transactions(symbol);

