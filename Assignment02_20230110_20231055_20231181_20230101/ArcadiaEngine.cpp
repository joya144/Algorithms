// ArcadiaEngine.cpp - STUDENT TEMPLATE
// TODO: Implement all the functions below according to the assignment requirements

#include "ArcadiaEngine.h"
#include <algorithm>
#include <queue>
#include <numeric>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>  // for runtime_error

using namespace std;

// =========================================================
// PART A: DATA STRUCTURES (Concrete Implementations)
// =========================================================


// O(1)
// --- 1. PlayerTable (Double Hashing) ---
class ConcretePlayerTable : public PlayerTable {
private:
    struct Player {
        int playerID;
        string name;

        Player() : playerID(-1), name("") {}
    };

    static const int TABLE_SIZE = 101;
    vector<Player> table;
    int count;

    int h1(int key) const {
        return key % TABLE_SIZE;
    }

    int h2(int key) const {
        return 97 - (key % 97);
    }


public:
    ConcretePlayerTable() : table(TABLE_SIZE), count(0) {}

    // O(1)
    void insert(int playerID, string name) override {
        if (count == TABLE_SIZE) {
            // throw runtime_error("Table is full");
            cout << "Table is full";
            return;
        }

        int index = h1(playerID);
        int step = h2(playerID);

        for (int i = 0; i < TABLE_SIZE; i++) {
            int probeIndex = (index + i * step) % TABLE_SIZE;

            if (table[probeIndex].playerID == -1) {
                table[probeIndex].playerID = playerID;
                table[probeIndex].name = name;
                count++;
                return;
            }
        }
        // throw runtime_error("Table is full");
        cout << "Table is full";
            return;
    }
    // O(1)
    string search(int playerID) override {
        int index = h1(playerID);
        int step = h2(playerID);

        for (int i = 0; i < TABLE_SIZE; i++) {
            int probeIndex = (index + i * step) % TABLE_SIZE;

            if (table[probeIndex].playerID == -1)
                return "";

            if (table[probeIndex].playerID == playerID)
                return table[probeIndex].name;
        }
        return "";
    }
};

// O(log n)
// --- 2. Leaderboard (Skip List) ---
class ConcreteLeaderboard : public Leaderboard {
private:
    struct SkipNode {
        int playerID;
        int score;
        vector<SkipNode*> forward;

        SkipNode(int id, int sc, int level)
            : playerID(id), score(sc), forward(level, nullptr) {}
    };

    static const int MAX_LEVEL = 16;
    float P = 0.5f;
    int currentLevel;
    SkipNode* header;

    int randomLevel() {
        int lvl = 1;
        while (((double)rand() / RAND_MAX) < P && lvl < MAX_LEVEL)
            lvl++;
        return lvl;
    }

    bool comesBefore(int score1, int id1, int score2, int id2) const {
        if (score1 != score2) return score1 > score2;
        return id1 < id2;
    }

    void deleteAllNodes() {
        SkipNode* curr = header->forward[0];
        while (curr) {
            SkipNode* next = curr->forward[0];
            delete curr;
            curr = next;
        }
        delete header;
    }

public:
    ConcreteLeaderboard() {
        srand(time(nullptr));  // seed random
        currentLevel = 1;
        header = new SkipNode(-1, INT_MAX, MAX_LEVEL);
    }

    ~ConcreteLeaderboard() {
        deleteAllNodes();
    }

    bool exists(int playerID) {
        SkipNode* curr = header->forward[0];
        while (curr) {
            if (curr->playerID == playerID) return true;
            curr = curr->forward[0];
        }
        return false;
    }

    // O(log n)
    void addScore(int playerID, int score) override {
        if (exists(playerID)) {
            removePlayer(playerID);
        }
        vector<SkipNode*> update(MAX_LEVEL, nullptr);
        SkipNode* curr = header;

        for (int i = currentLevel - 1; i >= 0; i--) {
            while (curr->forward[i] &&
                   comesBefore(curr->forward[i]->score,
                               curr->forward[i]->playerID,
                               score, playerID)) {
                curr = curr->forward[i];
            }
            update[i] = curr;
        }

        int newLevel = randomLevel();
        if (newLevel > currentLevel) {
            for (int i = currentLevel; i < newLevel; i++)
                update[i] = header;
            currentLevel = newLevel;
        }

        SkipNode* newNode = new SkipNode(playerID, score, newLevel);
        for (int i = 0; i < newLevel; i++) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }
    }

    void removePlayer(int playerID) override {
        SkipNode* target = nullptr;
        SkipNode* curr = header;

        while (curr->forward[0]) {
            if (curr->forward[0]->playerID == playerID) {
                target = curr->forward[0];
                break;
            }
            curr = curr->forward[0];
        }
        if (!target) return;

        vector<SkipNode*> update(MAX_LEVEL, nullptr);
        curr = header;
        for (int i = currentLevel - 1; i >= 0; i--) {
            while (curr->forward[i] &&
                   comesBefore(curr->forward[i]->score,
                               curr->forward[i]->playerID,
                               target->score, target->playerID)) {
                curr = curr->forward[i];
            }
            update[i] = curr;
        }

        for (int i = 0; i < currentLevel; i++) {
            if (update[i]->forward[i] == target)
                update[i]->forward[i] = target->forward[i];
        }

        delete target;

        while (currentLevel > 1 && header->forward[currentLevel - 1] == nullptr)
            currentLevel--;
    }

    // O(n)
    vector<int> getTopN(int n) override {
        vector<int> result;
        SkipNode* curr = header->forward[0];
        while (curr && n--) {
            result.push_back(curr->playerID);
            curr = curr->forward[0];
        }
        return result;
    }
};


// O(log n)
// --- 3. AuctionTree (Red-Black Tree) ---
class ConcreteAuctionTree : public AuctionTree {
private:
    enum Color { RED, BLACK };

    struct Node {
        int itemID;
        int price;
        Color color;
        Node* left;
        Node* right;
        Node* parent;

        Node(int id, int pr, Node* nil)
            : itemID(id), price(pr), color(RED), left(nil), right(nil), parent(nil) {}
    };

    Node* root;
    Node* NIL;

    bool comesBefore(int price1, int id1, int price2, int id2) const {
        if (price1 != price2) return price1 > price2;
        return id1 < id2;
    }

    void rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != NIL) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == NIL) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        if (x->right != NIL) x->right->parent = y;
        x->parent = y->parent;
        if (y->parent == NIL) root = x;
        else if (y == y->parent->left) y->parent->left = x;
        else y->parent->right = x;
        x->right = y;
        y->parent = x;
    }


    void insertFix(Node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotateLeft(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotateRight(z->parent->parent);
                }
            } else {
                Node* y = z->parent->parent->left;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotateRight(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotateLeft(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    void transplant(Node* u, Node* v) {
        if (u->parent == NIL) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        v->parent = u->parent;
    }

    Node* minimum(Node* x) {
        while (x->left != NIL) x = x->left;
        return x;
    }

    void deleteFix(Node* x) {
        while (x != root && x->color == BLACK) {
            Node* w;
            if (x == x->parent->left) {
                w = x->parent->right;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rotateLeft(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == BLACK && w->right->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->right->color == BLACK) {
                        w->left->color = BLACK;
                        w->color = RED;
                        rotateRight(w);
                        w = x->parent->right;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    rotateLeft(x->parent);
                    x = root;
                }
            } else {
                w = x->parent->left;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rotateRight(x->parent);
                    w = x->parent->left;
                }
                if (w->left->color == BLACK && w->right->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->left->color == BLACK) {
                        w->right->color = BLACK;
                        w->color = RED;
                        rotateLeft(w);
                        w = x->parent->left;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    rotateRight(x->parent);
                    x = root;
                }
            }
        }
        x->color = BLACK;
    }

    void deleteNode(Node* z) {
        Node* y = z;
        Node* x;
        Color yOriginalColor = y->color;

        if (z->left == NIL) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == NIL) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            yOriginalColor = y->color;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }

        delete z;
        if (yOriginalColor == BLACK) deleteFix(x);
    }

    // O(N) 
    Node* findNodeByID(Node* node, int itemID) {
        if (node == NIL) return nullptr;
        Node* found = findNodeByID(node->left, itemID);
        if (found) return found;
        if (node->itemID == itemID) return node;
        return findNodeByID(node->right, itemID);
    }

    void deleteAll(Node* node) {
        if (node == NIL) return;
        deleteAll(node->left);
        deleteAll(node->right);
        delete node;
    }

public:
    ConcreteAuctionTree() {
        NIL = new Node(-1, -1, nullptr);
        NIL->color = BLACK;
        NIL->left = NIL->right = NIL;
        NIL->parent = NIL;
        root = NIL;
    }

    ~ConcreteAuctionTree() {
        deleteAll(root);
        delete NIL;
    }

    // O(log n)
    void insertItem(int itemID, int price) override {
        Node* z = new Node(itemID, price, NIL);
        Node* y = NIL;
        Node* x = root;

        while (x != NIL) {
            y = x;
            if (comesBefore(price, itemID, x->price, x->itemID))
                x = x->left;
            else
                x = x->right;
        }

        z->parent = y;
        if (y == NIL) root = z;
        else if (comesBefore(price, itemID, y->price, y->itemID))
            y->left = z;
        else
            y->right = z;

        z->left = NIL;
        z->right = NIL;
        z->color = RED;

        insertFix(z);
    }

    // O(log n)
    void deleteItem(int itemID) override {
        Node* z = findNodeByID(root, itemID);
        if (z) deleteNode(z);
    }
};

// =========================================================
// PART B: INVENTORY SYSTEM (Dynamic Programming)
// =========================================================

// O(n × sum)
// 1. Loot Splitting (Partition Problem) - Optimized with long long for large sums
int InventorySystem::optimizeLootSplit(int n, vector<int>& coins) {
    long long total = 0;
    for (int coin : coins) {
        total += coin;
    }
    if (total == 0) return 0;
    long long half = total / 2;

    vector<bool> dp(half + 1, false);
    dp[0] = true;

    for (int coin : coins) {
        if (coin > half) continue;
        for (long long j = half; j >= coin; --j) {
            if (dp[j - coin]) {
                dp[j] = true;
            }
        }
    }

    long long closest_sum_S1 = 0;
    for (long long i = half; i >= 0; --i) {
        if (dp[i]) {
            closest_sum_S1 = i;
            break;
        }
    }
    return total - 2 * closest_sum_S1;
}

// O(n × W)
// 2. Inventory Packer (Knapsack) - 1D DP for memory efficiency
int InventorySystem::maximizeCarryValue(int capacity, vector<pair<int, int>>& items) {
    int n = items.size();
    vector<int> dp(capacity + 1, 0);

    for (int i = 0; i < n; ++i) {
        int w = items[i].first;
        int v = items[i].second;
        if (w > capacity) continue;
        for (int j = capacity; j >= w; --j) {
            dp[j] = max(dp[j], dp[j - w] + v);
        }
    }
    return dp[capacity];
}

// O(n)
// 3. Chat Autocorrect (String DP) - Fixed: No invalid char check, modulo added
long long InventorySystem::countStringPossibilities(string s) {
    const long long MOD = 1000000007LL;
    int n = s.size();
    if (n == 0) return 1;

    vector<long long> dp(n + 1, 0);
    dp[0] = 1;

    dp[1] = 1;

    for (int i = 2; i <= n; ++i) {
        dp[i] = dp[i - 1];

        if (s[i-2] == s[i-1] && (s[i-2] == 'u' || s[i-2] == 'n')) {
            dp[i] = (dp[i] + dp[i - 2]) % MOD;
        }
        dp[i] %= MOD;
    }
    return dp[n];
}

// =========================================================
// PART C: WORLD NAVIGATOR (Graphs)
// =========================================================

// 1
// O(V + E)
bool WorldNavigator::pathExists(int n, vector<vector<int>>& edges, int source, int dest) {
    if (source == dest) return true;

    vector<vector<int>> adj(n);
    for (const auto& e : edges) {
        int u = e[0], v = e[1];
        adj[u].push_back(v);
        adj[v].push_back(u);  // bidirectional
    }

    vector<bool> visited(n, false);
    queue<int> q;
    q.push(source);
    visited[source] = true;

    while (!q.empty()) {
        int curr = q.front(); q.pop();
        for (int nei : adj[curr]) {
            if (!visited[nei]) {
                visited[nei] = true;
                q.push(nei);
            }
        }
    }
    return visited[dest];
}


// 2
// O(E log V)
long long WorldNavigator::minBribeCost(int n, int m, long long goldRate, long long silverRate, vector<vector<int>>& roadData) {
    vector<tuple<long long, int, int>> edges;
    for (const auto& r : roadData) {
        long long gold = r[2];
        long long silver = r[3];
        long long cost = gold * goldRate + silver * silverRate;
        edges.emplace_back(cost, r[0], r[1]);
    }
    sort(edges.begin(), edges.end());

    vector<int> parent(n);
    vector<int> rank(n, 0);
    for (int i = 0; i < n; ++i) parent[i] = i;

    auto find = [&](auto&& self, int x) -> int {
        if (parent[x] != x) parent[x] = self(self, parent[x]);
        return parent[x];
    };

    auto unite = [&](int x, int y) -> bool {
        int px = find(find, x), py = find(find, y);
        if (px == py) return false;
        if (rank[px] < rank[py]) swap(px, py);
        parent[py] = px;
        if (rank[px] == rank[py]) ++rank[px];
        return true;
    };

    long long total = 0;
    int used = 0;
    for (auto& [cost, u, v] : edges) {
        if (unite(u, v)) {
            total += cost;
            if (++used == n - 1) return total;
        }
    }
    return (used == n - 1) ? total : -1LL;
}


// 3
// O(V^3)
string WorldNavigator::sumMinDistancesBinary(int n, vector<vector<int>>& roads) {
    const long long INF = 1LL << 60;
    vector<vector<long long>> dist(n, vector<long long>(n, INF));

    for (int i = 0; i < n; ++i) dist[i][i] = 0;

    for (const auto& r : roads) {
        int u = r[0], v = r[1], w = r[2];
        dist[u][v] = min(dist[u][v], (long long)w);
        dist[v][u] = min(dist[v][u], (long long)w);
    }

    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (dist[i][k] < INF && dist[k][j] < INF)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);

    long long total = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (dist[i][j] < INF)
                total += dist[i][j];


    if (total == 0) return "0";
    string res;
    while (total > 0) {
        res = char('0' + (total % 2)) + res;
        total /= 2;
    }
    return res;
}


// =========================================================
// PART D: SERVER KERNEL (Greedy)
// =========================================================

// O(n log n)
int ServerKernel::minIntervals(vector<char>& tasks, int n) {
    map<char, int> freq;
    for (char t : tasks) freq[t]++;

    priority_queue<pair<int, char>> pq;
    for (auto& p : freq) pq.push({p.second, p.first});

    queue<pair<int, pair<int, char>>> cooldown;
    int time = 0;

    while (!pq.empty() || !cooldown.empty()) {
        time++;

        while (!cooldown.empty() && cooldown.front().first == time) {
            pq.push(cooldown.front().second);
            cooldown.pop();
        }

        if (!pq.empty()) {
            auto cur = pq.top(); pq.pop();
            cur.first--;
            if (cur.first > 0) {
                cooldown.push({time + n + 1, cur});
            }
        }
    }
    return time;
}
// =========================================================
// FACTORY FUNCTIONS (Required for Testing)
// =========================================================

extern "C" {
    PlayerTable* createPlayerTable() { return new ConcretePlayerTable(); }
    Leaderboard* createLeaderboard() { return new ConcreteLeaderboard(); }
    AuctionTree* createAuctionTree() { return new ConcreteAuctionTree(); }
}