#ifndef CL_DATABASE_H
#define CL_DATABASE_H

#include <exception>
#include <iostream>
#include <filesystem>
#include <list>
#include <string>
#include <variant>
#include <sqlite3.h>

class DatabaseException : std::exception
{
    public:
    explicit DatabaseException (const std::string& What, const std::string& fileName );
};

class Database{

    private:
        std::string file;
        sqlite3 *db = nullptr;

        void openConn( int flags);
    public:
        Database(std::string _file);
        ~Database(void);
        void execute(std::string statement, std::variant<std::string,int,bool> params,int len);
        void query(std::string statement);

};


#endif