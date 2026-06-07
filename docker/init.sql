CREATE EXTENSION IF NOT EXISTS "pgcrypto";

-- Users / auth
CREATE TABLE IF NOT EXISTS users (
    id            UUID        PRIMARY KEY DEFAULT gen_random_uuid(),
    username      TEXT        NOT NULL UNIQUE,
    password_hash TEXT        NOT NULL,
    role          TEXT        NOT NULL DEFAULT 'agent'  CHECK (role IN ('agent', 'admin')),
    created_at    TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    updated_at    TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

-- Chat sessions
CREATE TABLE IF NOT EXISTS chat_sessions (
    id         UUID        PRIMARY KEY DEFAULT gen_random_uuid(),
    user_id    UUID        NOT NULL REFERENCES users(id) ON DELETE CASCADE,
    started_at TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    ended_at   TIMESTAMPTZ,
    summary    TEXT
);

-- Individual chat messages
CREATE TABLE IF NOT EXISTS chat_messages (
    id         BIGSERIAL   PRIMARY KEY,
    session_id UUID        NOT NULL REFERENCES chat_sessions(id) ON DELETE CASCADE,
    role       TEXT        NOT NULL CHECK (role IN ('user', 'assistant')),
    content    TEXT        NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

-- Call logs
CREATE TABLE IF NOT EXISTS call_logs (
    id              BIGSERIAL   PRIMARY KEY,
    customer_name   TEXT        NOT NULL,
    customer_phone  TEXT        NOT NULL,
    agent_id        UUID        REFERENCES users(id),
    call_type       TEXT        NOT NULL CHECK (call_type IN ('inbound', 'outbound')),
    status          TEXT        NOT NULL DEFAULT 'open'
                                CHECK (status IN ('open', 'in_progress', 'resolved', 'escalated')),
    notes           TEXT,
    duration_secs   INT,
    started_at      TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    ended_at        TIMESTAMPTZ,
    created_at      TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    updated_at      TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

-- Indexes
CREATE INDEX IF NOT EXISTS idx_chat_messages_session ON chat_messages(session_id);
CREATE INDEX IF NOT EXISTS idx_call_logs_agent       ON call_logs(agent_id);
CREATE INDEX IF NOT EXISTS idx_call_logs_status      ON call_logs(status);
CREATE INDEX IF NOT EXISTS idx_call_logs_started     ON call_logs(started_at DESC);

-- Default admin user (password: changeme — CHANGE IN PRODUCTION)
INSERT INTO users (username, password_hash, role)
VALUES ('admin', crypt('changeme', gen_salt('bf', 12)), 'admin')
ON CONFLICT (username) DO NOTHING;

