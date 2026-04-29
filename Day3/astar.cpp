#include<iostream>
#include<vector>
#include<queue>
#include<cmath>
#include<Eigen/Dense>
#include<memory>
#include<algorithm>
/*
A*算法实现 
    输入最初节点，推入open_list，
    读取open_list中总代价最小的节点，在bool矩阵中标记为已访问，弹出
        ->要求有一个优先队列和一个bool矩阵
            ->要求有重载的比较伪函数
    判断是否为终点，
        如果是回溯节点->要求节点有父节点指针
        返回一个链表
    如果不是，
        扩展节点，
        判断能否到达->要求有地图bool矩阵和判断函数
        计算代价，->要求有计算曼哈顿距离的函数
        推入open_list
进行一个路径的打印->要求有一个路径打印函数
*/
struct Node
{
    int x, y;//本节点坐标
    int cost_from_start;//从起点到本节点的代价
    int cost_to_goal;//从本节点到终点的代价
    int total_cost;//总代价
    std::shared_ptr<Node> parent;//父节点指针
    Node(int x, int y)://初始化
        x(x), y(y), cost_from_start(0),
        cost_to_goal(0), total_cost(0), parent(nullptr)
        {}
};
//此处进行节点结构体定义
using Map = Eigen::MatrixXi;
using coordinate = std::pair<int, int>;
using PtrToNode = std::shared_ptr<Node>;
//此处进行记号，简称一些类型
std::vector<std::pair<int, int>> 
    astar(
    const Map& map, 
    const std::pair<int, int>& start,
    const std::pair<int, int>& goal);
bool is_accessible(const Map& map, const coordinate& next_node_coord);
int manhattan_distance(const coordinate& a, const coordinate& b);
void print_path(Map map,const std::vector<coordinate>& path);
//此处进行函数声明
int main()
{
    Map map(10, 10);
    map <<  0,0,0,1,1,0,0,0,1,1,
            1,0,1,1,0,0,1,0,0,1,
            0,0,1,0,0,1,1,1,0,0,
            0,1,1,0,1,0,0,1,1,0,
            0,0,0,0,1,1,0,0,1,0,
            1,1,0,1,0,0,0,1,0,0,
            1,0,0,1,1,0,1,1,0,1,
            0,0,1,0,0,0,0,1,0,1,
            0,1,1,1,0,1,0,0,0,0,
            0,0,0,1,1,1,1,0,1,0;
    coordinate start = {0, 0};
    coordinate goal = {9, 9};
    auto path = astar(map, start, goal);
    print_path(map, path);
    return 0;
}
//调用的函数
//重载比较函数
struct CompareNode
{
    bool operator()(const PtrToNode& a, const PtrToNode& b)
    {
        return a->total_cost > b->total_cost;//优先队列中总代价小的优先
    }
};
//astar算法实现
std::vector<std::pair<int, int>> 
    astar(
    const Map& map, 
    const coordinate& start,
    const coordinate& goal)
{
    std::priority_queue<PtrToNode, std::vector<PtrToNode>, CompareNode> 
        open_list;
    std::vector<coordinate> 
        path;
    //bool二维数组判断有没有处理过这个数据，没处理false，处理过true
    std::vector<std::vector<bool>> 
        visited(map.rows(), std::vector<bool>(map.cols(), false)) ;
    auto start_node = std::make_shared<Node>(start.first, start.second);
    open_list.push(start_node);
    auto directions = std::vector<coordinate>{
        {0, 1}, {0, -1}, {1, 0}, {-1, 0}
    };
    while(!open_list.empty())
    {
        auto current_node = open_list.top();
        visited[current_node->x][current_node->y] = true;
        open_list.pop();
        //判断是否为终点
        if(current_node->x == goal.first && current_node->y == goal.second)
        {
            //回溯路径
            while(current_node != nullptr)
            {
                path.emplace_back(current_node->x, current_node->y);
                current_node = current_node->parent;
            }
            std::reverse(path.begin(), path.end());
            return path;
        }
        //若不是，开始探索
        for(const auto& direction: directions)
        {
            coordinate next_node_coord = 
                {current_node->x + direction.first,
                current_node->y + direction.second};
            //判断能否到达
            if(is_accessible(map, next_node_coord) && !visited[next_node_coord.first][next_node_coord.second])
            {
                //创建新节点
                auto next_node = std::make_shared<Node>(next_node_coord.first, next_node_coord.second);
                next_node->cost_from_start = current_node->cost_from_start + 1;
                next_node->cost_to_goal = manhattan_distance(next_node_coord, goal);
                next_node->total_cost = next_node->cost_from_start + next_node->cost_to_goal;
                next_node->parent = current_node;
                open_list.push(next_node);
            }
        }
    }
    std::cout << "No path found!" << std::endl; 
    return path;//如果没有路径，返回空路径
}
bool is_accessible(const Map& map, const coordinate& next_node_coord)
{
    int x = next_node_coord.first;
    int y = next_node_coord.second;
    //判断是否越界
    if(x < 0 || x >= map.rows() || y < 0 || y >= map.cols() || map(x, y) == 1)
    {
        return false;
    }
    return true;
}
int manhattan_distance(const coordinate& a, const coordinate& b)
{
    return std::abs(a.first - b.first) + std::abs(a.second - b.second);
}
void print_path(Map map,const std::vector<coordinate>& path)
{
    for(const auto& coord: path)
    {
        map(coord.first, coord.second) = 2;//用2表示路径
    }
    std::cout << map << std::endl;
}