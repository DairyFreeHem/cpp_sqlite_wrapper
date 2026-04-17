#include "includes/cl_database.h"

Database::Database(std::string _file)
{
    if (_file.length() > 3) {
        if (std::filesystem::exists(_file)) {
            this->file = _file;
        }
        else {
            throw DatabaseException("File doesn't exist", _file);
        }
    }
    else {
        throw std::length_error("file path too short");
    }
}

Database::~Database(void){

    if (this->db != nullptr) {
        sqlite3_close_v2(this->db);
    }
}

void Database::openConn(int flags)
{
    char *errMsg = 0;
    int returnCode = 0;
    
    returnCode = sqlite3_open_v2(this->file.c_str(), &this->db, flags, NULL);
    if (returnCode) {
        throw DatabaseException(sqlite3_errmsg(this->db),this->file);
    }
}


void Database::execute(std::string statement, std::variant<std::string,int,bool> params, int len)
{
    
}
DatabaseException::DatabaseException(const std::string& what,  const std::string& fileName)
{
    std::cerr << "Error opening SqliteDB " << what << " file:" << fileName << std::endl;
}