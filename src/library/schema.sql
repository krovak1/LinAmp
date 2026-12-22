PRAGMA foreign_keys = ON;
CREATE TABLE IF NOT EXISTS tracks (
 id INTEGER PRIMARY KEY,
 path TEXT NOT NULL UNIQUE,
 title TEXT NOT NULL DEFAULT '',
 artist TEXT NOT NULL DEFAULT '',
 album TEXT NOT NULL DEFAULT '',
 genre TEXT NOT NULL DEFAULT '',
 year INTEGER,
 duration_ms INTEGER NOT NULL DEFAULT 0 CHECK(duration_ms >= 0),
 rating INTEGER NOT NULL DEFAULT 0 CHECK(rating BETWEEN 0 AND 5),
 play_count INTEGER NOT NULL DEFAULT 0 CHECK(play_count >= 0),
 added_at INTEGER NOT NULL DEFAULT (unixepoch()),
 last_played_at INTEGER
);
CREATE INDEX IF NOT EXISTS tracks_artist_album ON tracks(artist COLLATE NOCASE, album COLLATE NOCASE);
CREATE INDEX IF NOT EXISTS tracks_title ON tracks(title COLLATE NOCASE);
CREATE TABLE IF NOT EXISTS playlists (
 id INTEGER PRIMARY KEY,
 name TEXT NOT NULL
);
CREATE TABLE IF NOT EXISTS playlist_entries (
 playlist_id INTEGER NOT NULL REFERENCES playlists(id) ON DELETE CASCADE,
 position INTEGER NOT NULL CHECK(position >= 0),
 track_id INTEGER NOT NULL REFERENCES tracks(id) ON DELETE CASCADE,
 PRIMARY KEY(playlist_id, position)
);
CREATE TABLE IF NOT EXISTS scrobble_queue (
 id INTEGER PRIMARY KEY,
 artist TEXT NOT NULL,
 title TEXT NOT NULL,
 album TEXT NOT NULL DEFAULT '',
 started_at INTEGER NOT NULL,
 duration_seconds INTEGER NOT NULL CHECK(duration_seconds >= 0),
 UNIQUE(artist,title,started_at)
);
