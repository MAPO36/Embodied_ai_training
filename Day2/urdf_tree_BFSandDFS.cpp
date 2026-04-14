/*
1.我要创建节点类，具备add公共方法，字符串实参初始化，具备专有子节点列表
2.我会写深度优先递归算法，打印出tree
3.我会写广度优先迭代算法，使用deque，打印出tree
4.我会构建一个树，并打印
*/
#include <iostream>
#include <vector>
#include <deque>
#include <string>
#include <memory>
//1.我要创建节点类，具备add公共方法，字符串实参初始化，具备专有子节点列表
class RobotLink
{
public:
    std::string name;
    RobotLink(std::string link_name): name(link_name){}
    std::vector<std::shared_ptr<RobotLink>> children;
    //存储此节点的子节点列表，父节点持有，多个函数使用，使用shared_ptr
    //将其他同类节点归入此节点的子节点的方法，命名为add_child_node
    //访问指针加入某集的铁律为const...&
    void add_child_node(const std::shared_ptr <RobotLink>& child_node)
    {
        //并入列表尾
        children.push_back(child_node);
    }
};
//2.我会写深度优先递归算法，打印出tree，命名print_tree_dfs，核心算法为按层数递归，
//指向子节点的指针为空时（证明已经为末尾节点）return
void print_tree_dfs (const std::shared_ptr<RobotLink>& current_root_node, int depth = 0)
{
    //基础情况
    if (!current_root_node)
        return;
    for(int i = 0; i < depth; i++)
    {
        std::cout << "  ";
    }
    std::cout << "|--->" << current_root_node -> name << std::endl;
    for(const auto& child_node: current_root_node -> children)
    {
        print_tree_dfs(child_node, depth + 1);
    }
}
//3.我会写广度优先迭代算法，使用deque，打印出tree，命名print_tree_bfs
//核心为创建节点队列，每次从头弹出，弹出节点取子节点，子节点从前向后进入队列，依次弹出，有些像深度优先，但并不递归
//所以我开始质疑这究竟是不是广度优先了。
//迭代终结条件为deque队列为空，即上一个弹出的节点并未索引到其子节点，且此刻已不存在其他未弹出节点
void print_tree_bfs(const std::shared_ptr<RobotLink>& current_root_link, int depth = 0)
{
    std::deque<std::pair<std::shared_ptr<RobotLink>, int>> current_node_deque;
    //迭代终结条件为deque队列为空，即上一个弹出的节点并未索引到其子节点，且此刻已不存在其他未弹出节点
    current_node_deque.emplace_back(current_root_link, depth);
    while(current_node_deque.empty() == false )
    {
        auto search_and_poped_node_pair = current_node_deque.front();
        current_node_deque.pop_front();
        auto search_and_poped_node = search_and_poped_node_pair.first;
        auto current_depth = search_and_poped_node_pair.second;
        for (auto it = search_and_poped_node -> children.rbegin();
             it != search_and_poped_node -> children.rend();
            it++)
        {
            current_node_deque.emplace_front(*it, current_depth + 1);
            //这里改为back,才符合广度优先逻辑，但front才可以输出树状结构
        }
        for(int i = 0; i < current_depth; i++)
        {
            std::cout << "  ";
        }
        std::cout << "|--->" << search_and_poped_node -> name << std::endl;
    }
}
//主程序
int main()
{
    //我会构建一个树
    auto base_link = std::make_shared<RobotLink>("base_link");
        auto FL_hip_front = std::make_shared<RobotLink>("FL_hip_front");
            auto FL_thigh_front = std::make_shared<RobotLink>("FL_thigh_front");
                auto FL_calf_front = std::make_shared<RobotLink>("FL_calf_front");
        auto RL_hip_front = std::make_shared<RobotLink>("RL_hip_front");
            auto RL_thigh_front = std::make_shared<RobotLink>("RL_thigh_front");
                auto RL_calf_front = std::make_shared<RobotLink>("RL_calf_front");
        auto FL_hip_back = std::make_shared<RobotLink>("FL_hip_back");
            auto FL_thigh_back = std::make_shared<RobotLink>("FL_thigh_back");
                auto FL_calf_back = std::make_shared<RobotLink>("FL_calf_back");
        auto RL_hip_back = std::make_shared<RobotLink>("RL_hip_back");
            auto RL_thigh_back = std::make_shared<RobotLink>("RL_thigh_back");
                auto RL_calf_back = std::make_shared<RobotLink>("RL_calf_back");
    base_link -> add_child_node(FL_hip_front);
        FL_hip_front -> add_child_node(FL_thigh_front);
            FL_thigh_front -> add_child_node(FL_calf_front);
    base_link -> add_child_node(RL_hip_front);
        RL_hip_front -> add_child_node(RL_thigh_front);
            RL_thigh_front -> add_child_node(RL_calf_front);
    base_link -> add_child_node(FL_hip_back);
        FL_hip_back -> add_child_node(FL_thigh_back);
            FL_thigh_back -> add_child_node(FL_calf_back);
    base_link -> add_child_node(RL_hip_back);
        RL_hip_back -> add_child_node(RL_thigh_back);
            RL_thigh_back -> add_child_node(RL_calf_back);
    print_tree_dfs(base_link);
    print_tree_bfs(base_link);
}