#include "rclcpp/rclcpp.hpp"
#include "rclcpp/timer.hpp"
#include "custom_interfaces/srv/controler_mode.hpp"

#include <memory>
#include <chrono>

using std::chrono_literals;

class Processing : public rclcpp::Node {
public:
    Processing():Node("Proccesing node")
    {   
        //Client creation for mode control service
        control_mode_client = this->create_client<custom_interfaces::srv::ControlerMode>("controler_service");
        //Parameter declaration
        this->declare_parameter("Mode", true);
        //Subscriber for parameter changes.
        param_subscriber_ = std::make_shared<rclcpp::ParameterEventHandler>(this); 
        //Parameter callback initiation
        

        // Set a callback function for control mode
        auto parameter_callback_function = [this](const rclcpp::Parameter & p) {
            auto request = std::make_shared<custom_interfaces::srv::ControlerMode::Request>();  
            request->control_mode = this->p.as_bool();
            while (!control_mode_client->wait_for_service(1s)) {
                if (!rclcpp::ok()) {
                    RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Interrupted while waiting for the service. Exiting.");
                    return;
                }
                    RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "service not available, waiting again...");
            }
            auto result = control_mode_client->async_send_request(request, std::bind(&Processing::response_callback, this,
            std::placeholders::_1));
        };
        param_handle = param_subscriber_->add_parameter_callback("Mode", parameter_callback_function);
    }
private:
    //Initiate class atributes
    std::shared_ptr<rclcpp::ParameterEventHandler> param_subscriber_;
    std::shared_ptr<rclcpp::ParameterCallbackHandle> param_handle;

    void response_callback(rclcpp::Client<custom_interfaces::srv::ControlerMode>::SharedFuture future){
        auto response = future.get();
        if (response -> sucess){
            RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Control mode set: %s", response->current_mode.c_str());
        } 
        else {
                RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Failed to call service controler_service");
        }
    }
}; 
