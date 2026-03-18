#include "MongoConfigManager.hpp"
#include "MongoConnectionManager.hpp"
#include <bsoncxx/exception/exception.hpp>

MongoConfigManager::MongoConfigManager(rclcpp::Node* parentNode, const std::string& dbName, const std::string& collectionName)
{
    m_parentNode = parentNode;
    m_dbName = dbName;
    m_collectionName = collectionName;
    m_activeConfigName = "default";
}

void MongoConfigManager::setupServices(const std::string& serviceNamespace)
{
    std::string prefix = serviceNamespace + "/";
    
    m_createService = m_parentNode->create_service<mongo_interface::srv::ConfigCrud>(
        prefix + "create",
        [this](const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response)
        {
            this->handleCreate(request, response);
        });

    m_readService = m_parentNode->create_service<mongo_interface::srv::ConfigCrud>(
        prefix + "read",
        [this](const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response)
        {
            this->handleRead(request, response);
        });

    m_updateService = m_parentNode->create_service<mongo_interface::srv::ConfigCrud>(
        prefix + "update",
        [this](const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response)
        {
            this->handleUpdate(request, response);
        });

    m_deleteService = m_parentNode->create_service<mongo_interface::srv::ConfigCrud>(
        prefix + "delete",
        [this](const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response)
        {
            this->handleDelete(request, response);
        });

    m_switchService = m_parentNode->create_service<mongo_interface::srv::ConfigCrud>(
        prefix + "switch",
        [this](const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response)
        {
            this->handleSwitch(request, response);
        });
}

std::string MongoConfigManager::getActiveConfigName() const
{
    return m_activeConfigName;
}

void MongoConfigManager::handleCreate(const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response)
{
    try
    {
        auto dbClient = MongoConnectionManager::getInstance().getClient();
        auto database = (*dbClient)[m_dbName];
        auto collection = database[m_collectionName];

        bsoncxx::document::value configData = bsoncxx::from_json(request->json_data);
        auto builder = bsoncxx::builder::stream::document{};
        bsoncxx::document::value docToInsert = builder << "config_name" << request->config_name << "data" << configData << bsoncxx::builder::stream::finalize;
        
        collection.insert_one(docToInsert.view());
        response->success = true;
        response->message = "Document created successfully.";
    }
    catch (const std::exception& e)
    {
        response->success = false;
        response->message = e.what();
    }
}

void MongoConfigManager::handleRead(const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response)
{
    try
    {
        auto dbClient = MongoConnectionManager::getInstance().getClient();
        auto database = (*dbClient)[m_dbName];
        auto collection = database[m_collectionName];

        auto filter = bsoncxx::builder::stream::document{} << "config_name" << request->config_name << bsoncxx::builder::stream::finalize;
        auto result = collection.find_one(filter.view());
        
        if (result)
        {
            response->success = true;
            response->json_response = bsoncxx::to_json(result->view());
            response->message = "Document found.";
        }
        else
        {
            response->success = false;
            response->message = "Document not found.";
        }
    }
    catch (const std::exception& e)
    {
        response->success = false;
        response->message = e.what();
    }
}

void MongoConfigManager::handleUpdate(const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response)
{
    try
    {
        auto dbClient = MongoConnectionManager::getInstance().getClient();
        auto database = (*dbClient)[m_dbName];
        auto collection = database[m_collectionName];

        auto filter = bsoncxx::builder::stream::document{} << "config_name" << request->config_name << bsoncxx::builder::stream::finalize;
        bsoncxx::document::value updatedData = bsoncxx::from_json(request->json_data);
        auto updateDoc = bsoncxx::builder::stream::document{} << "$set" << bsoncxx::builder::stream::open_document << "data" << updatedData << bsoncxx::builder::stream::close_document << bsoncxx::builder::stream::finalize;
        
        auto result = collection.update_one(filter.view(), updateDoc.view());
        
        if (result && result->modified_count() > 0)
        {
            response->success = true;
            response->message = "Document updated.";
        }
        else
        {
            response->success = false;
            response->message = "Document not found or no changes made.";
        }
    }
    catch (const std::exception& e)
    {
        response->success = false;
        response->message = e.what();
    }
}

void MongoConfigManager::handleDelete(const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response)
{
    try
    {
        auto dbClient = MongoConnectionManager::getInstance().getClient();
        auto database = (*dbClient)[m_dbName];
        auto collection = database[m_collectionName];

        auto filter = bsoncxx::builder::stream::document{} << "config_name" << request->config_name << bsoncxx::builder::stream::finalize;
        auto result = collection.delete_one(filter.view());
        
        if (result && result->deleted_count() > 0)
        {
            response->success = true;
            response->message = "Document deleted.";
        }
        else
        {
            response->success = false;
            response->message = "Document not found.";
        }
    }
    catch (const std::exception& e)
    {
        response->success = false;
        response->message = e.what();
    }
}

void MongoConfigManager::handleSwitch(const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response)
{
    m_activeConfigName = request->config_name;
    response->success = true;
    response->message = "Active configuration switched to: " + m_activeConfigName;
    RCLCPP_INFO(m_parentNode->get_logger(), "Switched active config to %s", m_activeConfigName.c_str());
}