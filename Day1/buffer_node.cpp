#include <vector>
#include <iostream>
#include <sstream>
#include <fstream>
#include <deque>
#include <string>
//先写一个类，要求滑动窗口只读入限定帧数据
class ObservationBuffer
{
private://等效于self.,以及只能内部调用的方法
    int window_size;
    std::deque<std::vector<float>> buffer;
public://接口
    //__init__
    ObservationBuffer(int size):
        window_size(size)
    {
        //pass
    }
    void push_observation(const std::vector<float> & observation)
    //只读加转引用万无一失
    {
        buffer.push_back(observation);
        //增加浮动窗口逻辑
        if (buffer.size() > window_size)
        {
            buffer.pop_front();
        }
    }
    void show_current_buffer()
    {
        std::cout << "current buffer has" << buffer.size() << "datas" << std::endl;
        for(size_t i = 0; i < buffer.size(); i++)
        {
            std::cout << "this is the " << i << " frame" << std::endl;
            for(float value : buffer[i])
            {
                std::cout<< "   data:" << value << std::endl;
            }
        }
        std::cout << "------------------------" << std::endl;
    }
};
//进入主程序，模拟输入
int main()
{
    //实例化
    ObservationBuffer inverted_pendulum_buffer(5);
    //解析csv文件
    std::ifstream file("telemetry.csv");
    if (!file.is_open())
    {
        std::cout << "ERROR: file'telemetry.csv' was not been opened" << std::endl;
        return 1;
    }
    //创建行字符串类，用于解析
    std::string row;
    int frame_count = 0;
    //确保进这一步之前，以后的文本是纯数字以及“,”，不然会报错
    /*
    使用
    std::string header;
    std::getline(file, header);
    吞掉表头
    */
    while(std::getline(file, row))
    {
        std::vector<float> current_file_data;
        std::stringstream row_stream(row);
        std::string value;
        while(std::getline(row_stream, value, ','))
        {
            current_file_data.push_back(std::stof(value));
        }
        inverted_pendulum_buffer.push_observation(current_file_data);
        std::cout <<"data of " << frame_count << " frame has already been parsed" << std::endl;
        inverted_pendulum_buffer.show_current_buffer();
        frame_count++;
    }
    return 0;
}