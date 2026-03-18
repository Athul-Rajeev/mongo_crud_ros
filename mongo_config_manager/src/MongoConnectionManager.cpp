#include "MongoConnectionManager.hpp"

std::unique_ptr<mongocxx::instance> MongoConnectionManager::m_dbInstance = nullptr;

MongoConnectionManager& MongoConnectionManager::getInstance(const std::string& uriString)
{
    static MongoConnectionManager instance(uriString);
    return instance;
}

MongoConnectionManager::MongoConnectionManager(const std::string& uriString)
{
    if (!m_dbInstance)
    {
        m_dbInstance = std::make_unique<mongocxx::instance>();
    }
    
    mongocxx::uri connectionUri{uriString};
    m_connectionPool = std::make_unique<mongocxx::pool>(connectionUri);
}

mongocxx::pool::entry MongoConnectionManager::getClient()
{
    return m_connectionPool->acquire();
}