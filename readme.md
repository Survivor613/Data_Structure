
---

# 🚚 数据结构 Project：Automatic Robot（SmartWarehouse AGV）

> **课程：数据结构（2025 秋）**

---

## 📌 目录

* [1. 解题思路](#1-解题思路)
* [2. 测试结果](#2-测试结果运行样例截图)
* [3. 遇到的问题与收获](#3-遇到的问题与收获)
* [4. 参考与致谢](#4-参考与致谢)

---

## 1. 解题思路

> ✅ **核心原则：严格遵守作业顺序**
> 机器人必须完成 `S → T → E`，直接 `S → E` 视为任务未完成。

我将路径规划拆分为两个阶段：

| 阶段      | 任务          | 算法      | 输出         |
| ------- | ----------- | ------- | ---------- |
| Stage 1 | `S → T`（取货） | BFS 最短路 | `path_S2T` |
| Stage 2 | `T → E`（送货） | BFS 最短路 | `path_T2E` |

当两段均存在时，合并为完整路径 `path` 并输出坐标序列；可视化时用 **`.` 标记第一段**、用 **`*` 标记第二段**，实现对 `T` 前后路径的有效区分。

> 💡 **可扩展性**：
> 这种写法天然支持未来扩展为 `S → T1 → T2 → … → E`（多次 BFS 串联）。

---

## 2. 测试结果（运行样例截图）

### ✅ 路径存在情况

![路径存在情况](路径存在情况.png)

### ⚠️ 电量不足情况

![电量不足情况](电量不足情况.png)

---

## 3. 遇到的问题与收获

### 收获一：让算法更灵活

> 🎯 我最大的收获是：**算法可以针对数据结构做“表达优化”**，让核心逻辑更纯粹。

#### ✅ 针对性改造点

* 使用 `map<Pos, bool> visited` 替代线性数组 `visited[]`

  * `Pos = pair<int,int>` 直接作为键，更贴合网格语义
* 用 `get_neighbours()` 把“越界/墙体过滤”下沉到 `WarehouseMap`

  * 让 BFS 主体只关心“扩展邻居”，更接近伪代码
* 用 `parents` 做前驱记录，实现“可输出路径”的 BFS

  * 仅判断可达性不够，本题必须输出路径序列

#### 📦 BFS 核心代码（折叠显示，报告更美观）

<details>
<summary><strong>点击展开：BFS with parent 回溯（返回最短路径）</strong></summary>

```cpp
vector<Pos> Robot::BFS(const Pos& start, const Pos& end) const {
    map<Pos, bool> visited;
    visited[start] = true;
    queue<Pos> Q;
    Q.push(start);

    map<Pos, Pos> parents;
    vector<Pos> path;

    while (!Q.empty()) {
        Pos curr_pos = Q.front();
        Q.pop();

        vector<Pos> neighbours = mp.get_neighbours(curr_pos);
        for (auto neighbour : neighbours) {
            if (visited[neighbour] == false) {
                visited[neighbour] = true;
                Q.push(neighbour);
                parents[neighbour] = curr_pos;

                if (neighbour == end) {
                    for (Pos pos = end; pos != start; pos = parents[pos]) {
                        path.push_back(pos);
                    }
                    path.push_back(start);
                    reverse(path.begin(), path.end());
                    return path;
                }
            }
        }
    }
    return {};
}
```

</details>

> ✅ 这段代码让我体会到：
> **数据结构设计** 能直接影响算法代码的“可读性”和“可维护性”。

---

### 收获二：更美丽的游戏

> 🧩 我刻意让模块之间低耦合：`WarehouseMap` 管环境，`Robot` 管行为，`main` 管流程串联。

#### ✅ 项目结构设计点（模块化）

* `WarehouseMap` 只处理地图功能：`passable / get_neighbours / render_maze`
* `Robot` 只处理路径规划：`BFS / find_path / detect_max_steps / visualize_path`
* `main()` 作为流程编排器：初始化 → 寻路 → 能量检测 → 输出/可视化

> ⭐ 这种写法受到该视频启发：\
> [https://www.bilibili.com/video/BV1VjvNz6EMJ/?spm_id_from=333.337.search-card.all.click](https://www.bilibili.com/video/BV1VjvNz6EMJ/?spm_id_from=333.337.search-card.all.click)

---

### 收获三：调试能力的提升——“从现象到原因”的定位路径

实现中我遇到的典型问题包括：

* ❌ 越界访问导致崩溃：`is_wall(pos)` 没有先判定 `is_valid(pos)`
* ❌ 条件写反：把墙当可走点（`passable` 逻辑）
* ❌ BFS 找到终点但仍返回无解：终止条件与返回逻辑设计不严谨
* ⚠️ `map` 的 `operator[]` 查询会隐式插入：导致 visited 结构变化超出预期

> 🛠️ 我逐渐形成了更可靠的调试顺序：
> **输入检查 → 边界条件 → 核心循环 → 终止条件 → 输出格式**

---

### 收获四：自然的扩展入口（面向未来）

当前结构可以平滑扩展：

* 多目标取货：`S → T1 → T2 → ... → E`
* 动态障碍：更新 `maze` 后重新规划
* 多机器人：引入“时间维”或 reservation table 做避碰

---

## 4. 参考与致谢

* 结构设计启发来源：
  [https://www.bilibili.com/video/BV1VjvNz6EMJ/?spm_id_from=333.337.search-card.all.click](https://www.bilibili.com/video/BV1VjvNz6EMJ/?spm_id_from=333.337.search-card.all.click)

---