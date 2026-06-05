#pragma once

#define vs std::vector<std::string>
#define vvs std::vector<std::vector<std::string>>

#include <sqlite3.h>
#include <iostream>
#include <string>
#include <vector>

class DBManager
{
private:
    sqlite3* db_;
public:
    DBManager(std::string path);
    ~DBManager();
    void CreateTable(const char* sql); // для создания и изменения таблицы (но не для SELECT)
    int EditTable(const std::string& sql, const vs& params); 
    vvs SelectTool(const std::string& sql, const vs& params);
private:
    sqlite3_stmt* Prepare(const std::string& sql);
};
 
