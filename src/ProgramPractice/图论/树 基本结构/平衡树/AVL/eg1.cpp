#include <iostream>
#include <algorithm>
#include <climits>
#include <cstring>

using namespace std;

// 最大操作数，决定了最多会产生多少个节点
const int MAXN = 100001;

int cnt = 0;  // 内存池计数器，当前分配到了第几个节点（数组下标）
int head = 0; // 根节点的下标（0代表空树/空节点）
struct node
{
    int u, v;
    bool operator<(const node &other) const
    {
        if (u == other.u)
            return v < other.v;
        else
            return u > other.u;
    }
} p[MAXN];
// 核心状态数组：用下标 i 代表一个节点，代替了 struct/class 里的成员变量
int key[MAXN];    // key[i] 表示节点 i 存放的实际数值
int height[MAXN]; // height[i] 表示以节点 i 为根的子树高度
int ls[MAXN];     // ls[i] 表示节点 i 的左儿子下标 (Left Son)
int rs[MAXN];     // rs[i] 表示节点 i 的右儿子下标 (Right Son)
// int key_count[MAXN]; // key_count[i] 表示节点 i 存放的数值出现的次数（词频压缩，处理重复值）
int siz[MAXN]; // siz[i] 表示以节点 i 为根的子树中，包含的数字总个数（含重复数字）

// 向上更新节点 i 的信息（当子节点发生变化时调用）
void up(int i)
{
    // 当前子树大小 = 左子树大小 + 右子树大小 + 当前节点自身的词频
    siz[i] = siz[ls[i]] + siz[rs[i]] + 1;
    // 当前节点高度 = 左右子树中较高的那个 + 1
    height[i] = max(height[ls[i]], height[rs[i]]) + 1;
}

// 左旋操作 (RR型失衡使用)
// 把 i 的右儿子 r 提上来，i 变成 r 的左儿子
int leftRotate(int i)
{
    int r = rs[i];
    rs[i] = ls[r]; // r 的左子树挂到 i 的右边
    ls[r] = i;     // i 成为 r 的左儿子
    up(i);         // 先更新在下面的 i
    up(r);         // 再更新在上面的 r
    return r;      // 返回新的根节点
}

// 右旋操作 (LL型失衡使用)
// 把 i 的左儿子 l 提上来，i 变成 l 的右儿子
int rightRotate(int i)
{
    int l = ls[i];
    ls[i] = rs[l]; // l 的右子树挂到 i 的左边
    rs[l] = i;     // i 成为 l 的右儿子
    up(i);
    up(l);
    return l; // 返回新的根节点
}

// AVL树核心：维持平衡
// 检查以 i 为根的树是否失衡，并执行对应的旋转
int maintain(int i)
{
    int lh = height[ls[i]];
    int rh = height[rs[i]];

    if (lh - rh > 1)
    { // 左边太高了 (L型失衡)
        // 判断是 LL 型还是 LR 型
        if (height[ls[ls[i]]] >= height[rs[ls[i]]])
        {
            // LL 型：左儿子的左子树更高，直接对 i 进行一次右旋
            i = rightRotate(i);
        }
        else
        {
            // LR 型：左儿子的右子树更高，先对左儿子左旋，再对 i 右旋
            ls[i] = leftRotate(ls[i]);
            i = rightRotate(i);
        }
    }
    else if (rh - lh > 1)
    { // 右边太高了 (R型失衡)
        // 判断是 RR 型还是 RL 型
        if (height[rs[rs[i]]] >= height[ls[rs[i]]])
        {
            // RR 型：右儿子的右子树更高，直接对 i 进行一次左旋
            i = leftRotate(i);
        }
        else
        {
            // RL 型：右儿子的左子树更高，先对右儿子右旋，再对 i 左旋
            rs[i] = rightRotate(rs[i]);
            i = leftRotate(i);
        }
    }
    return i;
}

// 插入操作的递归实现
int add(int i, int num, int pos)
{
    // node cur = p[num];
    if (i == 0)
    {                               // 找到空位了，分配新节点
        key[++cnt] = num;           // 从内存池(cnt)中拿出一个新位置
        siz[cnt] = height[cnt] = 1; // 初始化新节点信息
        return cnt;
    }
    if (pos <= siz[ls[i]])
    {
        ls[i] = add(ls[i], num, pos); // 往左找
    }
    else
    {
        // pos-=siz[ls[i]]+1
        rs[i] = add(rs[i], num, pos - 1 - siz[ls[i]]); // 往右找
    }
    up(i);              // 更新当前节点信息
    return maintain(i); // 调整平衡并返回当前子树的根
}

// 插入操作对外的接口
void add(int num)
{
    head = add(head, num, p[num].v);
}
void print(int i)
{
    if (i == 0)
        return;
    print(ls[i]);
    cout << p[key[i]].u << " " << p[key[i]].v << "\n";
    print(rs[i]);
}
void print()
{
    print(head);
    cout << endl;
}
int main()
{
    ios::sync_with_stdio(false); // 取消 cin 同步，加速 I/O
    cin.tie(nullptr);
    int n;
    cin >> n;
    // int h, v;
    for (int i = 1, x, y; i <= n; i++)
    {
        cin >> p[i].u >> p[i].v;
    }
    sort(p + 1, p + n + 1);
    for (int i = 1; i <= n; i++)
    {
        add(i);
    }
    print();
    // clear();
    return 0;
}

// class Solution
// {
// private:
//     // 将原本的全局变量改为类的成员变量
//     // 题目限制 N <= 2000，数组开 2005 绰绰有余
//     int cnt;
//     int head;
//     int height[2005];
//     int ls[2005];
//     int rs[2005];
//     int siz[2005];

//     // key 数组现在用来存每个人的具体信息 vector<int> {h, k}
//     vector<int> key[2005];

//     void up(int i)
//     {
//         siz[i] = siz[ls[i]] + siz[rs[i]] + 1;
//         height[i] = max(height[ls[i]], height[rs[i]]) + 1;
//     }

//     int leftRotate(int i)
//     {
//         int r = rs[i];
//         rs[i] = ls[r];
//         ls[r] = i;
//         up(i);
//         up(r);
//         return r;
//     }

//     int rightRotate(int i)
//     {
//         int l = ls[i];
//         ls[i] = rs[l];
//         rs[l] = i;
//         up(i);
//         up(l);
//         return l;
//     }

//     int maintain(int i)
//     {
//         int lh = height[ls[i]];
//         int rh = height[rs[i]];

//         if (lh - rh > 1)
//         {
//             if (height[ls[ls[i]]] >= height[rs[ls[i]]])
//             {
//                 i = rightRotate(i);
//             }
//             else
//             {
//                 ls[i] = leftRotate(ls[i]);
//                 i = rightRotate(i);
//             }
//         }
//         else if (rh - lh > 1)
//         {
//             if (height[rs[rs[i]]] >= height[ls[rs[i]]])
//             {
//                 i = leftRotate(i);
//             }
//             else
//             {
//                 rs[i] = rightRotate(rs[i]);
//                 i = leftRotate(i);
//             }
//         }
//         return i;
//     }

//     // 按相对位置（索引）插入元素
//     int add(int i, int pos, vector<int> &person)
//     {
//         if (i == 0)
//         {
//             key[++cnt] = person;
//             siz[cnt] = height[cnt] = 1;
//             ls[cnt] = rs[cnt] = 0; // 必须手动清空左右儿子，防止脏数据
//             return cnt;
//         }

//         // 如果要插入的索引 pos <= 左子树大小，说明应该插在左边
//         if (pos <= siz[ls[i]])
//         {
//             ls[i] = add(ls[i], pos, person);
//         }
//         else
//         {
//             // 插在右边时，必须减去左子树大小以及当前根节点 (1)
//             rs[i] = add(rs[i], pos - siz[ls[i]] - 1, person);
//         }

//         up(i);
//         return maintain(i);
//     }

//     // 中序遍历，将排好序的树转化为最终输出的二维数组
//     void inorder(int i, vector<vector<int>> &res)
//     {
//         if (i == 0)
//             return;
//         inorder(ls[i], res);
//         res.push_back(key[i]);
//         inorder(rs[i], res);
//     }

// public:
//     vector<vector<int>> reconstructQueue(vector<vector<int>> &people)
//     {
//         // 初始化多测变量
//         cnt = 0;
//         head = 0;
//         memset(siz, 0, sizeof(siz));
//         memset(height, 0, sizeof(height));

//         // 核心贪心排序：
//         // 1. 身高 h 降序排列 (高的在前面)
//         // 2. 身高相同时，k 升序排列 (k 小的在前面)
//         sort(people.begin(), people.end(), [](const vector<int> &a, const vector<int> &b)
//              {
//             if (a[0] == b[0]) return a[1] < b[1];
//             return a[0] > b[0]; });

//         // 将排序后的每个人，按他们的 k 值作为索引，插入到 AVL 树中
//         for (auto &p : people)
//         {
//             head = add(head, p[1], p);
//         }

//         // 收集答案
//         vector<vector<int>> ans;
//         inorder(head, ans);
//         return ans;
//     }
// };