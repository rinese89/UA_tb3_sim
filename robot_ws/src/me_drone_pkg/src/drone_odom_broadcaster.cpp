#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <tf2_ros/transform_broadcaster.h>
#include <px4_msgs/msg/vehicle_odometry.hpp>

class DroneTFBroadcaster : public rclcpp::Node {
public:
    DroneTFBroadcaster()
    : Node("drone_odom_broadcaster")
    {
        tf_broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);

        rclcpp::QoS qos_profile(rclcpp::QoSInitialization::from_rmw(rmw_qos_profile_sensor_data));
        qos_profile.best_effort();

        odom_sub_ = this->create_subscription<px4_msgs::msg::VehicleOdometry>(
            "/fmu/out/vehicle_odometry", qos_profile,
            std::bind(&DroneTFBroadcaster::odom_callback, this, std::placeholders::_1));
    }

private:
    void odom_callback(const px4_msgs::msg::VehicleOdometry::SharedPtr msg)
    {
        geometry_msgs::msg::TransformStamped transform;

        // Timestamp
        transform.header.stamp = this->get_clock()->now();

        // Frame names
        transform.header.frame_id = "odom_drone";
        transform.child_frame_id = "drone_base";

        // Translation
        transform.transform.translation.x = msg->position[1];
        transform.transform.translation.y = msg->position[0];
        transform.transform.translation.z = -(msg->position[2]);

        // Rotation (cuaternión)
        transform.transform.rotation.x = msg->q[0];
        transform.transform.rotation.y = msg->q[1];
        transform.transform.rotation.z = msg->q[2];
        transform.transform.rotation.w = msg->q[3];

        // Publicar en /tf
        tf_broadcaster_->sendTransform(transform);
    }

    rclcpp::Subscription<px4_msgs::msg::VehicleOdometry>::SharedPtr odom_sub_;
    std::shared_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DroneTFBroadcaster>());
    rclcpp::shutdown();
    return 0;
}
