#pragma once

const int INIT_ROUND = 0;
const int CORRECT_ANSWER_WEIGHT = 1000;
const int DECEIVED_PLAYER_WEIGHT = 500;

constexpr const char* CREATE_TABLE = "CREATE TABLE IF NOT EXISTS Topic ("
                    "topic_id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "topic_name VARCHAR(50) CONSTRAINT topic_name_uq UNIQUE"
                    ");"
                    "CREATE TABLE IF NOT EXISTS Question ("
                    "question_id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "topic_id INTEGER, "
                    "question_text TEXT NOT NULL CONSTRAINT question_sp_uq UNIQUE, "
                    "question_answer VARCHAR(50) NOT NULL, "
                    "question_helpers TEXT NOT NULL,"
                    "CONSTRAINT question_topic_id_fk FOREIGN KEY (topic_id) REFERENCES topic(topic_id)"
                    ");";