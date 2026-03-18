#pragma once

#include <rclcpp/rclcpp.hpp>
#include <bsoncxx/json.hpp>
#include <bsoncxx/builder/stream/document.hpp>
#include <string>
#include <memory>
#include "mongo_interface/srv/config_crud.hpp"

class MongoConfigManager
{
public:
    MongoConfigManager(rclcpp::Node* parentNode, const std::string& dbName, const std::string& collectionName);
    ~MongoConfigManager() = default;

    void setupServices(const std::string& serviceNamespace);
    std::string getActiveConfigName() const;

private:
    rclcpp::Node* m_parentNode;
    std::string m_dbName;
    std::string m_collectionName;
    std::string m_activeConfigName;
    
    rclcpp::Service<mongo_interface::srv::ConfigCrud>::SharedPtr m_createService;
    rclcpp::Service<mongo_interface::srv::ConfigCrud>::SharedPtr m_readService;
    rclcpp::Service<mongo_interface::srv::ConfigCrud>::SharedPtr m_updateService;
    rclcpp::Service<mongo_interface::srv::ConfigCrud>::SharedPtr m_deleteService;
    rclcpp::Service<mongo_interface::srv::ConfigCrud>::SharedPtr m_switchService;

    void handleCreate(const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response);
    void handleRead(const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response);
    void handleUpdate(const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response);
    void handleDelete(const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response);
    void handleSwitch(const std::shared_ptr<mongo_interface::srv::ConfigCrud::Request> request, std::shared_ptr<mongo_interface::srv::ConfigCrud::Response> response);
};