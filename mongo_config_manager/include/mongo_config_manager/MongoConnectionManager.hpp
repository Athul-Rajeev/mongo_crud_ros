#pragma once

#include <mongocxx/instance.hpp>
#include <mongocxx/pool.hpp>
#include <memory>
#include <string>

class MongoConnectionManager
{
public:
    static MongoConnectionManager& getInstance(const std::string& uriString = "");
    mongocxx::pool::entry getClient();

private:
    MongoConnectionManager(const std::string& uriString);
    ~MongoConnectionManager() = default;

    MongoConnectionManager(const MongoConnectionManager&) = delete;
    MongoConnectionManager& operator=(const MongoConnectionManager&) = delete;

    static std::unique_ptr<mongocxx::instance> m_dbInstance;
    std::unique_ptr<mongocxx::pool> m_connectionPool;
};
