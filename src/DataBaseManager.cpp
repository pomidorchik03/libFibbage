#include "DataBaseManager.h"

DBManager::DBManager(std::string path)
{
    int exit = sqlite3_open(path.c_str(), &db_);

    if (exit != SQLITE_OK)
    {
        std::cerr << "[DBManager] Error connection: " << sqlite3_errmsg(db_) << std::endl;
    }
}

DBManager::~DBManager()
{
    if (db_)
    {
        sqlite3_close(db_);
    }
}

void DBManager::CreateTable(const char* sql)
{
    char* errorMessage;
    int exit = sqlite3_exec(db_, sql, nullptr, 0, &errorMessage);

    if (exit != SQLITE_OK) 
    {
        std::cerr << "[DBManager::CreateTable] Error create table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage);
    }
}

int DBManager::EditTable(const std::string& sql, const vs& params)
{
    sqlite3_stmt* stmt = Prepare(sql);
    if (stmt == nullptr) 
    {
        return 0;
    }

    for (int i = 0; i < params.size(); ++i)
    {
        sqlite3_bind_text(stmt, i + 1, params[i].c_str(), -1, SQLITE_TRANSIENT);
    }

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE)
    {
        std::cerr << "[DBManager::EditTable] Error edit table: " << sqlite3_errmsg(db_) << "\n";
    }

    int rows_changes = sqlite3_changes(db_);
    return rows_changes;
}


std::vector<std::vector<std::string>> DBManager::SelectTool(const std::string& sql, const vs& params)
{
    std::vector<std::vector<std::string>> result = {};
    sqlite3_stmt* stmt = Prepare(sql);
    if (stmt == nullptr) 
    {
        return {};
    }

    for (int i = 0; i < params.size(); ++i)
    {
        sqlite3_bind_text(stmt, i + 1, params[i].c_str(), -1, SQLITE_TRANSIENT);
    }

    int columnCount = sqlite3_column_count(stmt);
    
    int rc;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        std::vector<std::string> row;

        for(int i = 0; i < columnCount; ++i)
        {
            const unsigned char* cell = sqlite3_column_text(stmt,i);

            if(cell) 
            {
                row.push_back(reinterpret_cast<const char*>(cell));
            }
            else 
            {
                row.push_back("");
            }
        }
        result.push_back(std::move(row));
    }  

    sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE)
    {
        std::cerr << "[DBManager::SelectTool] Error select data: " << sqlite3_errmsg(db_) << "\n" ;
        return {};
    }

    return result;
}

sqlite3_stmt* DBManager::Prepare(const std::string& sql)
{
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) 
    {
        std::cerr << "[DBManager::Prepare] Error prepare: " << sqlite3_errmsg(db_) << "\n";
        return nullptr; 
    }
    
    return stmt;
}