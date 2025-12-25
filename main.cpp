#include <iostream>
#include <vector>
#include <utility>
#include <string>
#include <queue>
#include <map>
#include <algorithm>

using namespace std;

using Pos = pair<int,int>;

// WarehouseMap 结构体

struct WarehouseMap {
    vector<string> maze;

    int M = 0;
    int N = 0;

    Pos S = {-1, -1};
    Pos T = {-1, -1};
    Pos E = {-1, -1};

    bool is_wall(const Pos& pos) const;
    bool is_valid(const Pos& pos) const;
    bool passable(const Pos& pos) const;
    vector<Pos> get_neighbours(Pos curr_pos) const;

    void change_maze(Pos pos, char character);
    void render_maze() const;
};

bool WarehouseMap::is_wall(const Pos& pos) const { return maze[pos.first][pos.second] == '1'; }

bool WarehouseMap::is_valid(const Pos& pos) const { return (pos.first >= 0 && pos.first < M && pos.second >= 0 && pos.second < N); }

bool WarehouseMap::passable(const Pos& pos) const { return (is_valid(pos) && !is_wall(pos)); }

vector<Pos> WarehouseMap::get_neighbours(Pos curr_pos) const {
    vector<Pos> neighbours;

    int curr_row = curr_pos.first;
    int curr_col = curr_pos.second;
    static constexpr int direction_row[4] = {1, -1, 0, 0};
    static constexpr int direction_col[4] = {0, 0, 1, -1};
    for (int i = 0; i < 4; i++){
        Pos neighbour = {curr_row + direction_row[i], curr_col + direction_col[i]};
        if (passable(neighbour)) { neighbours.push_back(neighbour); }
    }

    return neighbours;
}

void WarehouseMap::change_maze(Pos pos, char character){
    maze[pos.first][pos.second] = character;
}

void WarehouseMap::render_maze() const {
    for (int i = 0; i < M; i++) cout << maze[i] << '\n';
}

// Robot 类

class Robot{
    public:
        Robot(WarehouseMap& mp, int K);
        bool find_path();
        bool detect_max_steps() const;
        void render_path() const;
        void visualize_path() const;

    private:
        vector<Pos> BFS(const Pos& start, const Pos& end) const; // find_path的辅助函数
        WarehouseMap& mp;
        vector<Pos> path_S2T, path_T2E, path;
        int steps;
        int max_steps;
};

Robot::Robot(WarehouseMap& mp, int K) : mp(mp), steps(0), max_steps(K) {}

vector<Pos> Robot::BFS(const Pos& start, const Pos& end) const {
    map<Pos, bool> visited;
    visited[start] = true;
    queue<Pos> Q;
    Q.push(start);

    map<Pos, Pos> parents;
    vector<Pos> path; // 待返回 path
    
    while (!Q.empty()){
        Pos curr_pos = Q.front();
        Q.pop();
        // 取当前位置的相邻位置，判断是否遍历过
        vector<Pos> neighbours = mp.get_neighbours(curr_pos);
        for (auto neighbour : neighbours){
            if (visited[neighbour] == false){
                visited[neighbour] = true;
                Q.push(neighbour);

                // 设置 neighbour的父节点为 curr_pos, 用于最后回溯得到路径
                parents[neighbour] = curr_pos;

                if (neighbour == end){
                    // 找到路径
                    // 先处理parents, 并 reverse 得到 path
                    for (Pos pos = end; pos != start; pos = parents[pos]){ path.push_back(pos); }
                    path.push_back(start);
                    reverse(path.begin(), path.end());
                    return path;
                }
            }
        }
    }
    
    // Q空, 未找到路径
    return {};
}

bool Robot::find_path(){
    path_S2T = BFS(mp.S, mp.T);
    path_T2E = BFS(mp.T, mp.E);

    if (!path_S2T.empty() && !path_T2E.empty()){ 
        // 两条路径均存在，合并为完整路径
        for (auto path_node : path_S2T) {
            path.push_back(path_node);
            ++steps;
        }
            
        path.pop_back();
        --steps;

        for (auto path_node : path_T2E) {
            path.push_back(path_node);
            ++steps;
        }

        --steps; // 第一步不算在总步数内

        return true; //找到完整路径
    }
    
    else return false;
}

bool Robot::detect_max_steps() const {
    return steps <= max_steps;
}

void Robot::render_path() const {
    for (auto path_node : path){
        cout << "(" << path_node.first << ", " << path_node.second << ")";
        if (path_node != mp.E) cout << " -> ";
        else cout << '\n';
    }
    cout << "总步数: " << steps << '\n';
    cout << "状态: 任务完成" << "\n\n";
}

void Robot::visualize_path() const {
    WarehouseMap path_mp = mp; // 只有类内全是值类型时候，才可以这样赋值实现深拷贝，否则会有浅拷贝风险

    cout << "可视化路径: " << '\n';

    // 渲染路径
    for (auto path_node : path_S2T){
        path_mp.change_maze(path_node, '.');
    }
    for (auto path_node : path_T2E){
        path_mp.change_maze(path_node, '*');
    }
    
    // 将 S, T, E 三个位置修改回来
    path_mp.change_maze(path_mp.S, 'S');
    path_mp.change_maze(path_mp.T, 'T');
    path_mp.change_maze(path_mp.E, 'E');

    path_mp.render_maze();
}

// 游戏主线部分
void load_maze(WarehouseMap& mp, int& K){
    
    cin >> mp.M >> mp.N >> K;

    // 设置为 M 行
    mp.maze.resize(mp.M);

    // 初始化迷宫
    for (int i = 0; i < mp.M; i++){
        cin >> mp.maze[i];
        for (int j = 0; j < mp.N; j++){
            char point = mp.maze[i][j];
            switch (point){
                case 'S':
                    mp.S = {i, j};
                    break;
                case 'T':
                    mp.T = {i, j};
                    break;
                case 'E':
                    mp.E = {i, j};
                    break;
                default:
                    break;
            }
        }
    }
}

int main(){
    // 初始化
    WarehouseMap map;
    int K; // 机器人电量
    
    // 游戏主循环
    load_maze(map, K);
    Robot robot(map, K);

    if (robot.find_path()){
        if (robot.detect_max_steps()){
            robot.render_path();
            robot.visualize_path();
        }
        else {
            cout << "电量不足";
        }
    }
    else{
        cout << "无解";
    }

}