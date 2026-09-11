#include <iostream>
#include <algorithm>
#include <climits>
#include <cstring>

using namespace std;

// 最大操作数，决定了最多会产生多少个节点
const int MAXN = 100001;

int cnt = 0;  // 内存池计数器，当前分配到了第几个节点（数组下标）
int head = 0; // 根节点的下标（0代表空树/空节点）

// 核心状态数组：用下标 i 代表一个节点，代替了 struct/class 里的成员变量
int key[MAXN];       // key[i] 表示节点 i 存放的实际数值
int height[MAXN];    // height[i] 表示以节点 i 为根的子树高度
int ls[MAXN];        // ls[i] 表示节点 i 的左儿子下标 (Left Son)
int rs[MAXN];        // rs[i] 表示节点 i 的右儿子下标 (Right Son)
int key_count[MAXN]; // key_count[i] 表示节点 i 存放的数值出现的次数（词频压缩，处理重复值）
int siz[MAXN];       // siz[i] 表示以节点 i 为根的子树中，包含的数字总个数（含重复数字）

// 向上更新节点 i 的信息（当子节点发生变化时调用）
void up(int i)
{
    // 当前子树大小 = 左子树大小 + 右子树大小 + 当前节点自身的词频
    siz[i] = siz[ls[i]] + siz[rs[i]] + key_count[i];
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
int add(int i, int num)
{
    if (i == 0)
    {                                                // 找到空位了，分配新节点
        key[++cnt] = num;                            // 从内存池(cnt)中拿出一个新位置
        key_count[cnt] = siz[cnt] = height[cnt] = 1; // 初始化新节点信息
        return cnt;
    }
    if (key[i] == num)
    {
        key_count[i]++; // 如果树中已经有这个数，直接增加词频即可
    }
    else if (key[i] > num)
    {
        ls[i] = add(ls[i], num); // 往左找
    }
    else
    {
        rs[i] = add(rs[i], num); // 往右找
    }
    up(i);              // 更新当前节点信息
    return maintain(i); // 调整平衡并返回当前子树的根
}

// 插入操作对外的接口
void add(int num)
{
    head = add(head, num);
}

// 查询 num 的排名 (严格小于 num 的数字个数)
int getRank(int i, int num)
{
    if (i == 0)
    {
        return 0; // 越界了，说明没有更小的了
    }
    if (key[i] >= num)
    {
        return getRank(ls[i], num); // 当前节点 >= num，去左子树继续找更小的
    }
    else
    {
        // 当前节点 < num，那么左子树所有数、以及当前节点自身的词频，都严格小于 num
        return siz[ls[i]] + key_count[i] + getRank(rs[i], num);
    }
}

// 排名对外接口 (题目要求排名是: 小于该数的个数 + 1)
int getRank(int num)
{
    return getRank(head, num) + 1;
}

// 辅助函数：当删除有两个儿子的节点时，用于提取并删除其右子树中最左的节点(即后继节点)
int removeMostLeft(int i, int mostLeft)
{
    if (i == mostLeft)
    {
        return rs[i]; // 找到了最左节点，用它的右子树顶替它的位置
    }
    else
    {
        ls[i] = removeMostLeft(ls[i], mostLeft); // 还没找到，继续往左走
        up(i);
        return maintain(i); // 沿途调整平衡
    }
}

// 删除操作的递归实现
int remove(int i, int num)
{
    if (key[i] < num)
    {
        rs[i] = remove(rs[i], num);
    }
    else if (key[i] > num)
    {
        ls[i] = remove(ls[i], num);
    }
    else
    { // 找到了要删除的节点
        if (key_count[i] > 1)
        {
            key_count[i]--; // 如果有多个重复值，删掉一个词频即可，最省事
        }
        else
        {
            // 只有 1 个，需要真正删除该节点
            if (ls[i] == 0 && rs[i] == 0)
            {
                return 0; // 叶子节点，直接干掉
            }
            else if (ls[i] != 0 && rs[i] == 0)
            {
                i = ls[i]; // 只有左儿子，左儿子顶替上来
            }
            else if (ls[i] == 0 && rs[i] != 0)
            {
                i = rs[i]; // 只有右儿子，右儿子顶替上来
            }
            else
            {
                // 最复杂的情况：左右儿子都有
                int mostLeft = rs[i]; // 找右子树
                while (ls[mostLeft] != 0)
                {
                    mostLeft = ls[mostLeft]; // 一直往左，找到后继节点 (右子树的最小值)
                }
                // 在右子树中把这个后继节点挖出来
                rs[i] = removeMostLeft(rs[i], mostLeft);
                // 用后继节点顶替当前要被删除的节点 i
                ls[mostLeft] = ls[i];
                rs[mostLeft] = rs[i];
                i = mostLeft; // i 的身份被替换
            }
        }
    }
    up(i);              // 更新尺寸和高度
    return maintain(i); // 重新平衡
}

// 删除对外接口，带了一个前置检验（如果不存在这个数，就不删）
void remove(int num)
{
    if (getRank(num) != getRank(num + 1))
    {
        head = remove(head, num);
    }
}

// 查询排名为 x 的数字是多少 (根据 size 找第 K 大)
int index(int i, int x)
{
    if (siz[ls[i]] >= x)
    {
        // 如果左子树的大小 >= x，说明第 x 个数一定在左子树里
        return index(ls[i], x);
    }
    else if (siz[ls[i]] + key_count[i] < x)
    {
        // 如果左子树 + 自身的数量还够不到 x，说明目标在右子树
        // 记得要减去左边和自身消耗掉的名额
        return index(rs[i], x - siz[ls[i]] - key_count[i]);
    }
    // 刚好卡在当前节点
    return key[i];
}

int index(int x)
{
    return index(head, x);
}

// 查询前驱：严格小于 num 的最大数
int pre(int i, int num)
{
    if (i == 0)
    {
        return INT_MIN; // 没找到
    }
    if (key[i] >= num)
    {
        // 当前节点太大了，只能去左边找更小的
        return pre(ls[i], num);
    }
    else
    {
        // 当前节点比 num 小，它是一个候选答案。
        // 再去它的右子树看看有没有比它更大、但依然小于 num 的数
        return max(key[i], pre(rs[i], num));
    }
}

int pre(int num)
{
    return pre(head, num);
}

// 查询后继：严格大于 num 的最小数
int post(int i, int num)
{
    if (i == 0)
    {
        return INT_MAX;
    }
    if (key[i] <= num)
    {
        // 当前节点太小了，去右边找更大的
        return post(rs[i], num);
    }
    else
    {
        // 当前节点比 num 大，它是一个候选答案。
        // 再去左子树找找有没有更逼近 num 的数
        return min(key[i], post(ls[i], num));
    }
}

int post(int num)
{
    return post(head, num);
}

// 多组测试数据时用来清空内存池
void clear()
{
    memset(key + 1, 0, cnt * sizeof(int));
    memset(height + 1, 0, cnt * sizeof(int));
    memset(ls + 1, 0, cnt * sizeof(int));
    memset(rs + 1, 0, cnt * sizeof(int));
    memset(key_count + 1, 0, cnt * sizeof(int));
    memset(siz + 1, 0, cnt * sizeof(int));
    cnt = 0;
    head = 0;
}

int main()
{
    ios::sync_with_stdio(false); // 取消 cin 同步，加速 I/O
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1, op, x; i <= n; i++)
    {
        cin >> op >> x;
        if (op == 1)
        {
            add(x);
        }
        else if (op == 2)
        {
            remove(x);
        }
        else if (op == 3)
        {
            cout << getRank(x) << "\n";
        }
        else if (op == 4)
        {
            cout << index(x) << "\n";
        }
        else if (op == 5)
        {
            cout << pre(x) << "\n";
        }
        else
        {
            cout << post(x) << "\n";
        }
    }
    clear();
    return 0;
}