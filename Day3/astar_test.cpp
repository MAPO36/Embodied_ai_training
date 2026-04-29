#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <Eigen/Dense>
#include <memory>
#include <algorithm>
using MapMatrix = Eigen::MatrixXi;
//网格节点
struct Node
{
    int x, y;//本节点坐标
    int cost_to_come;//从起点到本节点的代价
    int cost_to_goal;//从本节点到终点的代价
    int total_cost;//总代价
    std::shared_ptr<Node> parent;//父节点指针
    Node(int x, int y): 
        x(x), y(y), cost_to_come(0), cost_to_goal(0),total_cost(0),parent(nullptr){}
};
using PtrToNode = std::shared_ptr<Node>;
//由于要使用proiority_queue，所以需要自定义重载
struct CompareNode
{
    bool operator()(const PtrToNode &a, const PtrToNode &b)
    {
        return a->total_cost > b->total_cost;
    }
};
//代价函数，使用曼哈顿距离
int manhattan(const PtrToNode& a, int node_x, int node_y)
{
    return std::abs(a->x - node_x) + std::abs(a->y - node_y);
}

//A*算法实现
bool is_accessible(const MapMatrix& map, int x, int y)
{
    if(x < 0 || x >= map.rows() || y < 0 || y >= map.cols() || map(x, y) == 1)
        return false;
    return true;
}
using coordinate = std::pair<int, int>;
std::vector<coordinate> astar(
    const MapMatrix& map, 
    const coordinate& start,
    const coordinate& goal)
{
    std::priority_queue<PtrToNode, std::vector<PtrToNode>, CompareNode> open_list;
    std::vector<coordinate> path;
    //bool二维数组判断有没有处理过这个数据
    std::vector<std::vector<bool>> not_visited(map.rows(), std::vector<bool>(map.cols(), true));
    auto start_node = std::make_shared<Node>(start.first, start.second);
    open_list.push(start_node);
    std::vector<std::pair<int, int>> directions = {
        {0, 1}, {0, -1}, {1, 0}, {-1, 0}
    };
    while(!open_list.empty())
    {
        auto current_node = open_list.top();
        not_visited[current_node->x][current_node->y] = false;
        open_list.pop();
        //终点判断，若是开始由指针回溯
        if(current_node->x == goal.first && current_node->y == goal.second)
        {
            while(current_node != nullptr)
            {
                path.emplace_back(current_node->x, current_node->y);
                current_node = current_node->parent;
            }
            //因为逆序所以反转
            std::reverse(path.begin(), path.end());
            //退出点
            return path;
        }
        for(const auto& direction: directions)
        {
            coordinate next_coordinate = {current_node->x + direction.first,
                                            current_node->y + direction.second};
            if(!(is_accessible(map, next_coordinate.first, next_coordinate.second) && not_visited[next_coordinate.first][next_coordinate.second]))
            //如果使用二维布尔矩阵就使用这个判断逻辑
                continue;
            else
            {
                auto next_node = std::make_shared<Node>(next_coordinate.first, next_coordinate.second);
                next_node->cost_to_come = current_node->cost_to_come + 1;
                next_node->cost_to_goal = manhattan(next_node,
                    goal.first, goal.second);
                next_node->total_cost = next_node->cost_to_come + next_node->cost_to_goal;
                next_node->parent = current_node;
                open_list.push(next_node);
            }
        }
    }
    return {};
}
//主程序
int main()
{
    MapMatrix map(5, 5);
    map << 0, 0, 0, 0, 0,
           0, 1, 1, 1, 0,
           0, 0, 0, 1, 0,
           0, 1, 0, 0, 0,
           0, 0, 0, 1, 0;
    coordinate start = {0, 0};
    coordinate goal = {4, 4};
    auto path = astar(map, start, goal);
    for(const auto& coordinate: path)
    {
        map(coordinate.first, coordinate.second) = 2;
    }
    std::cout << map << std::endl;
}