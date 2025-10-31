std_msgs/Header header

# common fields
byte tb2_state
bool common_allow

# role specific fields
bool is_slave_found
float64 delta_course_angle
geometry_msgs/PoseStamped slave_pose
nav_msgs/Path slave_to_tb2_path

bool full_gas
