#include <iostream>
#include <vector>
#include <cmath>
//使用结构体，定义二维坐标点
struct Point2D 
{
    double x;
    double y;
};
int main()
{
    //创建动态数组以存入路径点
    std::vector<Point2D> robot_trajectory;
    std::cout << "开始记录目标轨迹" << std::endl;
    //画一个半径为5的圆，等分20个路径点
    double radius = 5.0;
    int step = 20;
    for (int i = 0; i<=step; i++)
    {
        double current_rad = (i * 2 * M_PI)/step;
        Point2D current_point;
        current_point.x = radius * std::cos(current_rad);
        current_point.y = radius * std::sin(current_rad);
        //塞入数组尾部
        robot_trajectory.push_back(current_point);
    }
    std::cout << "我们记录了" << robot_trajectory.size() << "个轨迹点" << std::endl;
    for (const auto & point: robot_trajectory)
    {
        std::cout << "坐标x：" << point.x << "  坐标y：" << point.y << std::endl;
    }
    return 0;
}
