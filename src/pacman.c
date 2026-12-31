#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define MAP_ROWS 21
#define MAP_COLS 20
#define DOT '.'
#define WALL '#'
#define EMPTY ' '
#define PACMAN 'P'
#define GHOST 'G'
#define NAME_LEN 16
#define GHOST_COUNT 4

static const int GHOST_HOME_ROW[GHOST_COUNT] = {1, 1, 19, 19};
static const int GHOST_HOME_COL[GHOST_COUNT] = {2, 16, 2, 16};

typedef struct {
    int r, c;
} Point;

typedef struct {
    char name[NAME_LEN];
    int score;
} LeaderboardEntry;

#define QUEUE_MAX (MAP_ROWS * MAP_COLS)

typedef struct {
    Point data[QUEUE_MAX];
    int front, rear;
} Queue;

void queue_init(Queue* q) {
    q->front = 0;
    q->rear = 0;
}

int queue_empty(Queue* q) {
    return q->front == q->rear;
}

int queue_full(Queue* q) {
    return (q->rear + 1) % QUEUE_MAX == q->front;
}

void queue_push(Queue* q, Point p) {
    if (queue_full(q)) return;
    q->data[q->rear] = p;
    q->rear = (q->rear + 1) % QUEUE_MAX;
}

Point queue_pop(Queue* q) {
    Point p = {-1, -1};
    if (queue_empty(q)) return p;
    p = q->data[q->front];
    q->front = (q->front + 1) % QUEUE_MAX;
    return p;
}

void sort(LeaderboardEntry* arr, int n) {
    if (!arr || n <= 1) return;
    LeaderboardEntry pivot = arr[n / 2];
    int i = 0, j = n - 1;
    while (i <= j) {
        while (arr[i].score > pivot.score ||
               (arr[i].score == pivot.score && strcmp(arr[i].name, pivot.name) < 0)) i++;
        while (arr[j].score < pivot.score ||
               (arr[j].score == pivot.score && strcmp(arr[j].name, pivot.name) > 0)) j--;
        if (i <= j) {
            LeaderboardEntry temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }
    if (j >= 0) sort(arr, j + 1);
    if (i < n) sort(arr + i, n - i);
}

typedef struct {
    int r, c;
} Dot;

typedef struct ListNode {
    Dot pos;
    struct ListNode* next;
} ListNode;

typedef struct {
    ListNode* head;
    int count;
} LinkedList;

void LinkedList_init(LinkedList* list) {
    list->head = NULL;
    list->count = 0;
}

void LinkedList_insert(LinkedList* list, Dot pos) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    if (!node) return;
    node->pos = pos;
    node->next = list->head;
    list->head = node;
    list->count++;
}

int LinkedList_remove(LinkedList* list, Dot pos) {
    ListNode* prev = NULL;
    ListNode* cur = list->head;
    while (cur) {
        if (cur->pos.r == pos.r && cur->pos.c == pos.c) {
            if (prev) prev->next = cur->next;
            else list->head = cur->next;
            free(cur);
            list->count--;
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}

void LinkedList_free(LinkedList* list) {
    ListNode* cur = list->head;
    while (cur) {
        ListNode* next = cur->next;
        free(cur);
        cur = next;
    }
    list->head = NULL;
    list->count = 0;
}

typedef int (*CompareFunc)(void* a, void* b);

typedef struct BinaryTreeNode {
    char name[16];
    struct BinaryTreeNode* left;
    struct BinaryTreeNode* right;
} BinaryTreeNode;

BinaryTreeNode* BinaryTree_create(const char* name) {
    BinaryTreeNode* node = (BinaryTreeNode*)malloc(sizeof(BinaryTreeNode));
    if (!node || !name) {
        free(node);
        return NULL;
    }
    strncpy(node->name, name, sizeof(node->name) - 1);
    node->name[sizeof(node->name) - 1] = '\0';
    node->left = node->right = NULL;
    return node;
}

void BinaryTree_insert_left(BinaryTreeNode* parent, BinaryTreeNode* child) {
    if (parent) parent->left = child;
}

void BinaryTree_insert_right(BinaryTreeNode* parent, BinaryTreeNode* child) {
    if (parent) parent->right = child;
}

void BinaryTree_free(BinaryTreeNode* root) {
    if (!root) return;
    BinaryTree_free(root->left);
    BinaryTree_free(root->right);
    free(root);
}

void BinaryTree_preorder(BinaryTreeNode* root) {
    if (!root) return;
    printf("%s ", root->name);
    BinaryTree_preorder(root->left);
    BinaryTree_preorder(root->right);
}

int BinaryTree_depth(BinaryTreeNode* root) {
    if (!root) return 0;
    int left = BinaryTree_depth(root->left);
    int right = BinaryTree_depth(root->right);
    return (left > right ? left : right) + 1;
}

int BinaryTree_count(BinaryTreeNode* root) {
    if (!root) return 0;
    return 1 + BinaryTree_count(root->left) + BinaryTree_count(root->right);
}

int BinaryTree_leaf_count(BinaryTreeNode* root) {
    if (!root) return 0;
    if (!root->left && !root->right) return 1;
    return BinaryTree_leaf_count(root->left) + BinaryTree_leaf_count(root->right);
}

BinaryTreeNode* BinaryTree_sample() {
    BinaryTreeNode* root = BinaryTree_create("RootSkill");
    BinaryTreeNode* left = BinaryTree_create("Attack");
    BinaryTreeNode* right = BinaryTree_create("Defense");
    BinaryTreeNode* leftleft = BinaryTree_create("Accelerate");
    BinaryTreeNode* leftright = BinaryTree_create("More One Life");
    BinaryTreeNode* rightleft = BinaryTree_create("Cross Wall");
    BinaryTreeNode* rightright = BinaryTree_create("Unbeatable");
    BinaryTree_insert_left(root, left);
    BinaryTree_insert_right(root, right);
    BinaryTree_insert_left(left, leftleft);
    BinaryTree_insert_right(left, leftright);
    BinaryTree_insert_left(right, rightleft);
    BinaryTree_insert_right(right, rightright);
    return root;
}

typedef struct {
    char grid[MAP_ROWS][MAP_COLS];
} Graph;

void graph_init(Graph* g, char grid[MAP_ROWS][MAP_COLS]) {
    for (int i = 0; i < MAP_ROWS; i++)
        for (int j = 0; j < MAP_COLS; j++)
            g->grid[i][j] = grid[i][j];
}

void init_pre(Point pre[MAP_ROWS][MAP_COLS]) {
    for (int i = 0; i < MAP_ROWS; i++)
        for (int j = 0; j < MAP_COLS; j++)
            pre[i][j].r = pre[i][j].c = -1;
}

int bfs_core(Graph* g, Point start, Point target,
             int vis[MAP_ROWS][MAP_COLS], Point pre[MAP_ROWS][MAP_COLS]) {
    if (!g || start.r < 0 || start.r >= MAP_ROWS || start.c < 0 || start.c >= MAP_COLS ||
        target.r < 0 || target.r >= MAP_ROWS || target.c < 0 || target.c >= MAP_COLS) return 0;
    if (g->grid[start.r][start.c] == WALL || g->grid[target.r][target.c] == WALL) return 0;
    Queue q;
    queue_init(&q);
    vis[start.r][start.c] = 1;
    queue_push(&q, start);
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    while (!queue_empty(&q)) {
        Point p = queue_pop(&q);
        if (p.r == target.r && p.c == target.c) return 1;
        for (int k = 0; k < 4; k++) {
            int nr = p.r + dr[k];
            int nc = p.c + dc[k];
            if (nr < 0 || nr >= MAP_ROWS || nc < 0 || nc >= MAP_COLS) continue;
            if (g->grid[nr][nc] == WALL || vis[nr][nc]) continue;
            vis[nr][nc] = 1;
            pre[nr][nc] = p;
            Point next = {nr, nc};
            queue_push(&q, next);
        }
    }
    return 0;
}

int backtrack_path(Point start, Point target, Point pre[MAP_ROWS][MAP_COLS], Point* path) {
    int len = 0;
    Point cur = target;
    Point tmp_path[MAP_ROWS * MAP_COLS];
    while (!(cur.r == start.r && cur.c == start.c) && len < MAP_ROWS * MAP_COLS &&
           cur.r >= 0 && cur.r < MAP_ROWS && cur.c >= 0 && cur.c < MAP_COLS) {
        tmp_path[len++] = cur;
        cur = pre[cur.r][cur.c];
    }
    if (cur.r != start.r || cur.c != start.c) return 0;
    if (len >= MAP_ROWS * MAP_COLS) return 0;
    tmp_path[len++] = start;
    for (int i = 0; i < len; i++) {
        if (path) path[i] = tmp_path[len-1-i];
    }
    return len;
}

int graph_bfs(Graph* g, Point start, Point target, Point* path, int* path_len) {
    int vis[MAP_ROWS][MAP_COLS] = {{0}};
    Point pre[MAP_ROWS][MAP_COLS];
    init_pre(pre);
    int found = bfs_core(g, start, target, vis, pre);
    if (!found) { if (path_len) *path_len = 0; return 0; }
    Point temp_path[MAP_ROWS * MAP_COLS];
    int len = backtrack_path(start, target, pre, path ? path : temp_path);
    if (path_len) *path_len = len;
    return len;
}

typedef struct {
    char grid[MAP_ROWS][MAP_COLS];
    LinkedList dots;
} Map;

typedef struct {
    int row, col;
    int score;
    int lives;
} Pacman;

typedef struct {
    int row, col;
} Ghost;

static char map_data[MAP_ROWS][MAP_COLS+1] = {
    "####################",
    "#....#.....#.....#.#",
    "#....#.....#.....#.#",
    "#..................#",
    "#..##..####..##....#",
    "#....#.....#.....#.#",
    "#....#.....#.....#.#",
    "######.#.##.#.######",
    "#    #.#.##.#.#    #",
    "######.#.##.#.######",
    "#..................#",
    "######.#.##.#.######",
    "#    #.#.##.#.#    #",
    "######.#.##.#.######",
    "#....#.....#.....#.#",
    "#....#.....#.....#.#",
    "#..##..####..##....#",
    "#..................#",
    "#....#.....#.....#.#",
    "#....#.....#.....#.#",
    "####################"
};

void map_init(Map* map) {
    for (int i = 0; i < MAP_ROWS; i++) {
        for (int j = 0; j < MAP_COLS; j++) {
            char c = map_data[i][j];
            map->grid[i][j] = c;
        }
    }
    LinkedList_init(&map->dots);
    for (int i = 0; i < MAP_ROWS; i++) {
        for (int j = 0; j < MAP_COLS; j++) {
            if (map->grid[i][j] == DOT) {
                Dot pos = {i, j};
                LinkedList_insert(&map->dots, pos);
            }
        }
    }
}

int map_eat_dot(Map* map, int row, int col) {
    if (!map || row < 0 || row >= MAP_ROWS || col < 0 || col >= MAP_COLS) return 0;
    if (map->grid[row][col] != DOT) return 0;
    Dot pos = {row, col};
    int removed = LinkedList_remove(&map->dots, pos);
    if (removed) {
        map->grid[row][col] = EMPTY;
        return 1;
    }
    return 0;
}

void pacman_init(Pacman* p, int row, int col) {
    p->row = row; p->col = col; p->score = 0; p->lives = 3;
}

void ghost_init(Ghost* g, int row, int col) {
    g->row = row; g->col = col;
}

void pacman_draw(Pacman* p, Map* map) {
    map->grid[p->row][p->col] = PACMAN;
}

void ghost_draw(Ghost* g, Map* map) {
    map->grid[g->row][g->col] = GHOST;
}

void ghost_move(Map* map, Ghost* ghost, Pacman* pacman) {
    Graph g;
    graph_init(&g, map->grid);
    Point path[MAP_ROWS * MAP_COLS];
    int path_len;
    Point ghost_start = {ghost->row, ghost->col};
    Point pacman_target = {pacman->row, pacman->col};
    if (graph_bfs(&g, ghost_start, pacman_target, path, &path_len)) {
        if (path_len > 1) {
            ghost->row = path[1].r;
            ghost->col = path[1].c;
        }
    }
}

static void handle_collision(Pacman* pacman, Ghost* ghosts, int* invincible, int* running) {
    pacman->lives--;
    if (pacman->lives <= 0) {
        *running = 0;
        return;
    }
    pacman->row = 10;
    pacman->col = 10;
    for (int i = 0; i < GHOST_COUNT; i++) {
        ghosts[i].row = GHOST_HOME_ROW[i];
        ghosts[i].col = GHOST_HOME_COL[i];
    }
    *invincible = 8;
}

void setup_console() {

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTitleA("Pacman Data Structure Edition");

    CONSOLE_FONT_INFOEX fontInfo;
    fontInfo.cbSize = sizeof(fontInfo);
    GetCurrentConsoleFontEx(hConsole, FALSE, &fontInfo);
    wcscpy(fontInfo.FaceName, L"Consolas");
    fontInfo.dwFontSize.Y = 16;
    SetCurrentConsoleFontEx(hConsole, FALSE, &fontInfo);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

static void set_color(HANDLE hConsole, WORD color) {
    SetConsoleTextAttribute(hConsole, color);
}

void map_draw(Map* map) {
    int ghost_color_idx = 0;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    const WORD ghost_colors[] = {
        FOREGROUND_RED | FOREGROUND_INTENSITY,
        FOREGROUND_BLUE | FOREGROUND_INTENSITY,
        FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY,
        FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY
    };

    for (int i = 0; i < MAP_ROWS; i++) {
        for (int j = 0; j < MAP_COLS; j++) {
            char c = map->grid[i][j];
            if (c == WALL) {
                set_color(hConsole, FOREGROUND_BLUE | FOREGROUND_INTENSITY);
                int up = (i > 0 && map->grid[i-1][j] == WALL);
                int down = (i < MAP_ROWS-1 && map->grid[i+1][j] == WALL);
                int left = (j > 0 && map->grid[i][j-1] == WALL);
                int right = (j < MAP_COLS-1 && map->grid[i][j+1] == WALL);

                if (up || down) printf("|");
                else if (left || right) printf("-");
                else printf("+");

            } else if (c == DOT) {
                set_color(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
                printf(".");
            } else if (c == PACMAN) {
                set_color(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
                printf("C");
            } else if (c == GHOST) {
                set_color(hConsole, ghost_colors[ghost_color_idx]);
                printf("G");
                ghost_color_idx = (ghost_color_idx + 1) % 4;
            } else {
                printf(" ");
            }
        }
        printf("\n");
        ghost_color_idx = 0;
    }

    set_color(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    printf("\nDots left: %d\n", map->dots.count);
}

void leaderboard_ui(LeaderboardEntry* lb, int n) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    sort(lb, n);

    set_color(hConsole, FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    printf("\n+======== Leaderboard ========+\n");

    for (int i = 0; i < n; i++) {
        printf("| ");
        if (i == 0) {
            set_color(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        } else {
            set_color(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        }
        printf("%-10s | %4d", lb[i].name, lb[i].score);
        set_color(hConsole, FOREGROUND_BLUE | FOREGROUND_INTENSITY);
        printf(" |\n");
    }

    printf("+===========================+\n");
    set_color(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void binarytree_print_with_color(BinaryTreeNode* node, int depth, int isRoot) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    for (int i = 0; i < depth; i++) {
        printf("| ");
    }
    if (depth > 0) {
        set_color(hConsole, FOREGROUND_BLUE | FOREGROUND_INTENSITY);
        printf("|-");
    }
    if (isRoot) {
        set_color(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        printf("%s\n", node->name);
    } else {
        set_color(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
        printf("%s\n", node->name);
    }
    if (node->left && node->right) {
        binarytree_print_with_color(node->left, depth+1, 0);
        binarytree_print_with_color(node->right, depth+1, 0);
    } else if (node->left) {
        binarytree_print_with_color(node->left, depth+1, 0);
    } else if (node->right) {
        binarytree_print_with_color(node->right, depth+1, 0);
    }
}

void binarytree_ui(BinaryTreeNode* root) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    set_color(hConsole, FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    printf("\n+====== Skill Tree ======+\n");
    if (root)
        binarytree_print_with_color(root, 0, 1);
    set_color(hConsole, FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    printf("+=======================+\n");

    set_color(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    printf("Total Skills: ");
    set_color(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("%d\n", BinaryTree_count(root));

    set_color(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    printf("Skills Level(Tree Depth): ");
    set_color(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("%d\n", BinaryTree_depth(root));

    set_color(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    printf("Real Powerful Skills(Leaf count): ");
    set_color(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("%d\n", BinaryTree_leaf_count(root));
}

static int test_total = 0;
static int test_failed = 0;

static void check_test(int condition, const char* name) {
    test_total++;
    if (!condition) {
        test_failed++;
        printf("[FAIL] %s\n", name);
    }
}

static int run_self_tests(void) {
    Queue q;
    queue_init(&q);
    check_test(queue_empty(&q), "queue starts empty");
    check_test(!queue_full(&q), "queue starts not full");
    Point a = {1, 2}, b = {3, 4}, c = {5, 6};
    queue_push(&q, a);
    queue_push(&q, b);
    queue_push(&q, c);
    check_test(!queue_empty(&q), "queue accepts elements");
    Point p = queue_pop(&q);
    check_test(p.r == 1 && p.c == 2, "queue pops first element");
    p = queue_pop(&q);
    check_test(p.r == 3 && p.c == 4, "queue pops second element");
    p = queue_pop(&q);
    check_test(p.r == 5 && p.c == 6, "queue pops third element");
    check_test(queue_empty(&q), "queue empty after draining");
    int ok = 1;
    for (int i = 0; i < QUEUE_MAX * 2; i++) {
        Point in = {i % MAP_ROWS, i % MAP_COLS};
        queue_push(&q, in);
        Point out = queue_pop(&q);
        if (out.r != in.r || out.c != in.c) ok = 0;
    }
    check_test(ok, "queue circular wrap-around");
    queue_init(&q);
    int stored = 0;
    while (!queue_full(&q)) {
        Point in = {stored, stored};
        queue_push(&q, in);
        stored++;
    }
    check_test(stored == QUEUE_MAX - 1, "queue capacity keeps one sentinel slot");
    p = queue_pop(&q);
    check_test(p.r == 0 && p.c == 0, "queue pops from full state");
    check_test(!queue_full(&q), "queue releases space after pop");
    queue_init(&q);
    p = queue_pop(&q);
    check_test(p.r == -1 && p.c == -1, "queue pop empty returns sentinel");

    LeaderboardEntry lb[5] = {
        {"Bob", 100}, {"Alice", 100}, {"Carol", 50}, {"Dave", 200}, {"Eve", 0}
    };
    sort(lb, 5);
    check_test(strcmp(lb[0].name, "Dave") == 0 && lb[0].score == 200, "sort highest score first");
    check_test(strcmp(lb[1].name, "Alice") == 0 && strcmp(lb[2].name, "Bob") == 0, "sort tie breaks by name");
    check_test(lb[3].score == 50 && lb[4].score == 0, "sort remaining order");
    ok = 1;
    for (int i = 1; i < 5; i++) {
        if (lb[i - 1].score < lb[i].score) ok = 0;
    }
    check_test(ok, "sort produces descending scores");

    LinkedList list;
    LinkedList_init(&list);
    check_test(list.head == NULL && list.count == 0, "list starts empty");
    Dot d1 = {1, 1}, d2 = {2, 2}, d3 = {3, 3};
    LinkedList_insert(&list, d1);
    LinkedList_insert(&list, d2);
    LinkedList_insert(&list, d3);
    check_test(list.count == 3 && list.head != NULL, "list inserts at head");
    check_test(list.head->pos.r == 3 && list.head->next->pos.r == 2, "list preserves insert order");
    check_test(LinkedList_remove(&list, d2) == 1 && list.count == 2, "list removes middle node");
    check_test(list.head->pos.r == 3 && list.head->next->pos.r == 1, "list links after removal");
    check_test(LinkedList_remove(&list, d3) == 1 && list.head->pos.r == 1, "list removes head node");
    check_test(LinkedList_remove(&list, (Dot){9, 9}) == 0 && list.count == 1, "list remove missing returns zero");
    check_test(LinkedList_remove(&list, d1) == 1 && list.head == NULL && list.count == 0, "list removes last node");
    LinkedList_insert(&list, d1);
    LinkedList_free(&list);
    check_test(list.head == NULL && list.count == 0, "list free resets structure");

    check_test(BinaryTree_count(NULL) == 0, "tree count empty");
    check_test(BinaryTree_depth(NULL) == 0, "tree depth empty");
    check_test(BinaryTree_leaf_count(NULL) == 0, "tree leaf count empty");
    BinaryTreeNode* root = BinaryTree_sample();
    check_test(BinaryTree_count(root) == 7, "tree count sample");
    check_test(BinaryTree_depth(root) == 3, "tree depth sample");
    check_test(BinaryTree_leaf_count(root) == 4, "tree leaf count sample");
    check_test(strcmp(root->name, "RootSkill") == 0 && strcmp(root->left->left->name, "Accelerate") == 0, "tree sample structure");
    BinaryTree_preorder(root);
    printf("\n");
    BinaryTreeNode* chain = BinaryTree_create("A");
    BinaryTreeNode* n2 = BinaryTree_create("B");
    BinaryTreeNode* n3 = BinaryTree_create("C");
    BinaryTreeNode* n4 = BinaryTree_create("D");
    BinaryTree_insert_left(chain, n2);
    BinaryTree_insert_left(n2, n3);
    BinaryTree_insert_left(n3, n4);
    check_test(BinaryTree_count(chain) == 4 && BinaryTree_depth(chain) == 4, "tree handles skew shape");
    check_test(BinaryTree_leaf_count(chain) == 1, "tree leaf count skew shape");
    BinaryTree_free(chain);
    BinaryTree_free(root);

    Map map;
    map_init(&map);
    check_test(map.dots.count == 218, "map loads every dot");
    ok = 1;
    for (int i = 0; i < MAP_ROWS; i++) {
        if (strlen(map_data[i]) != MAP_COLS) ok = 0;
    }
    check_test(ok, "map rows have fixed width");
    Graph graph;
    graph_init(&graph, map.grid);
    Point start = {1, 2};
    Point target = {10, 10};
    Point path[MAP_ROWS * MAP_COLS];
    int path_len = 0;
    int found = graph_bfs(&graph, start, target, path, &path_len);
    check_test(found > 0 && path_len > 1, "bfs finds a path");
    check_test(path_len == 18, "bfs path length matches known shortest distance");
    check_test(path[0].r == start.r && path[0].c == start.c, "bfs path starts at source");
    check_test(path[path_len - 1].r == target.r && path[path_len - 1].c == target.c, "bfs path ends at target");
    ok = 1;
    for (int i = 1; i < path_len; i++) {
        int distance = abs(path[i].r - path[i - 1].r) + abs(path[i].c - path[i - 1].c);
        if (distance != 1 || map.grid[path[i].r][path[i].c] == WALL) ok = 0;
    }
    check_test(ok, "bfs path steps are adjacent and walkable");
    int length_without_path = 0;
    found = graph_bfs(&graph, start, target, NULL, &length_without_path);
    check_test(found > 0 && length_without_path == path_len, "bfs supports null path output");
    Point same = {1, 2};
    found = graph_bfs(&graph, same, same, path, &path_len);
    check_test(found == 1 && path_len == 1 && path[0].r == same.r && path[0].c == same.c, "bfs handles identical endpoints");
    Point wall = {0, 0};
    path_len = -1;
    found = graph_bfs(&graph, wall, target, path, &path_len);
    check_test(found == 0 && path_len == 0, "bfs rejects wall start");
    path_len = -1;
    found = graph_bfs(&graph, wall, wall, path, &path_len);
    check_test(found == 0 && path_len == 0, "bfs rejects identical wall endpoints");
    Point outside = {-1, -1};
    path_len = -1;
    found = graph_bfs(&graph, outside, outside, path, &path_len);
    check_test(found == 0 && path_len == 0, "bfs rejects out of bounds endpoints");
    path_len = -1;
    found = graph_bfs(NULL, start, target, path, &path_len);
    check_test(found == 0 && path_len == 0, "bfs rejects null graph");
    int reachable = 1;
    for (int i = 0; i < MAP_ROWS; i++) {
        for (int j = 0; j < MAP_COLS; j++) {
            if (map.grid[i][j] == DOT) {
                Point dot = {i, j};
                if (graph_bfs(&graph, start, dot, NULL, NULL) <= 0) reachable = 0;
            }
        }
    }
    check_test(reachable, "all dots reachable from spawn area");

    Map play;
    map_init(&play);
    int before = play.dots.count;
    check_test(map_eat_dot(&play, 10, 10) == 1, "eat dot removes existing dot");
    check_test(play.dots.count == before - 1 && play.grid[10][10] == EMPTY, "eat dot updates map and count");
    check_test(map_eat_dot(&play, 10, 10) == 0 && play.dots.count == before - 1, "eat missing dot is harmless");
    check_test(map_eat_dot(&play, -1, 0) == 0 && map_eat_dot(&play, MAP_ROWS, 0) == 0,
               "eat dot rejects out of bounds coordinates");
    ok = 1;
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (map.grid[GHOST_HOME_ROW[i]][GHOST_HOME_COL[i]] == WALL) ok = 0;
    }
    check_test(ok, "all ghost spawn points are walkable");
    ok = 1;
    for (int i = 0; i < GHOST_COUNT; i++) {
        Point spawn = {GHOST_HOME_ROW[i], GHOST_HOME_COL[i]};
        if (graph_bfs(&graph, spawn, target, NULL, NULL) <= 0) ok = 0;
    }
    check_test(ok, "all ghost spawn points connect to pacman spawn");
    int all_reached = 1;
    for (int gi = 0; gi < GHOST_COUNT; gi++) {
        Ghost ghost;
        Pacman pacman;
        ghost_init(&ghost, GHOST_HOME_ROW[gi], GHOST_HOME_COL[gi]);
        pacman_init(&pacman, 10, 10);
        int reached = 0;
        int valid = 1;
        for (int i = 0; i < MAP_ROWS * MAP_COLS && !reached; i++) {
            ghost_move(&play, &ghost, &pacman);
            if (ghost.row < 0 || ghost.row >= MAP_ROWS || ghost.col < 0 || ghost.col >= MAP_COLS ||
                play.grid[ghost.row][ghost.col] == WALL) valid = 0;
            if (ghost.row == pacman.row && ghost.col == pacman.col) reached = 1;
        }
        if (!reached || !valid) all_reached = 0;
    }
    check_test(all_reached, "all four ghosts follow bfs path to pacman");
    Pacman hitPacman;
    Ghost hitGhosts[GHOST_COUNT];
    pacman_init(&hitPacman, 4, 5);
    for (int i = 0; i < GHOST_COUNT; i++) {
        ghost_init(&hitGhosts[i], 10, 10);
    }
    int hitInvincible = 0;
    int hitRunning = 1;
    handle_collision(&hitPacman, hitGhosts, &hitInvincible, &hitRunning);
    ok = hitPacman.lives == 2 && hitPacman.row == 10 && hitPacman.col == 10 &&
         hitInvincible == 8 && hitRunning == 1;
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (hitGhosts[i].row != GHOST_HOME_ROW[i] || hitGhosts[i].col != GHOST_HOME_COL[i]) ok = 0;
    }
    check_test(ok, "collision costs one life and resets positions");
    hitPacman.lives = 1;
    hitInvincible = 0;
    hitRunning = 1;
    handle_collision(&hitPacman, hitGhosts, &hitInvincible, &hitRunning);
    check_test(hitPacman.lives == 0 && hitRunning == 0, "collision ends game at zero lives");
    LinkedList_free(&play.dots);
    LinkedList_free(&map.dots);
    printf("Self-test: %d checks, %d failed\n", test_total, test_failed);
    return test_failed ? 1 : 0;
}

static int key_down(int key) {
    if (GetForegroundWindow() != GetConsoleWindow()) return 0;
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

static int run_demo(const char* part) {
    if (!part) return 1;
    if (strcmp(part, "leaderboard") == 0) {
        LeaderboardEntry lb[5] = {
            {"Alice", 120}, {"Bob", 200}, {"Carol", 150}, {"You", 80}, {"Test", 0}
        };
        leaderboard_ui(lb, 5);
        return 0;
    }
    if (strcmp(part, "skilltree") == 0) {
        BinaryTreeNode* root = BinaryTree_sample();
        binarytree_ui(root);
        BinaryTree_free(root);
        return 0;
    }
    Map map;
    Pacman pacman;
    Ghost ghosts[GHOST_COUNT];
    map_init(&map);
    pacman_init(&pacman, 10, 10);
    for (int i = 0; i < GHOST_COUNT; i++) {
        ghost_init(&ghosts[i], GHOST_HOME_ROW[i], GHOST_HOME_COL[i]);
    }
    if (strcmp(part, "play") == 0) {
        for (int step = 0; step < 8; step++) {
            pacman.col--;
            if (map_eat_dot(&map, pacman.row, pacman.col)) pacman.score += 10;
        }
    }
    Map display = map;
    for (int i = 0; i < GHOST_COUNT; i++) {
        ghost_draw(&ghosts[i], &display);
    }
    pacman_draw(&pacman, &display);
    map_draw(&display);
    set_color(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    printf("\nName: You  Score: %d  Lives: %d\n", pacman.score, pacman.lives);
    printf("Move: WASD / Arrow keys   Pause: P   Quit: Q\n");
    LinkedList_free(&map.dots);
    return 0;
}

int main(int argc, char** argv) {
    if (argc > 1 && strcmp(argv[1], "--test") == 0) {
        return run_self_tests();
    }
    if (argc > 1 && strcmp(argv[1], "--demo") == 0) {
        return run_demo(argc > 2 ? argv[2] : "start");
    }
    setup_console();
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    Map map;
    Pacman pacman;
    Ghost ghosts[GHOST_COUNT];
    LeaderboardEntry lb[5] = {
        {"Alice", 120}, {"Bob", 200}, {"Carol", 150}, {"You", 0}, {"Test", 0}
    };
    char playerName[NAME_LEN] = "You";
    srand((unsigned int)time(NULL));
    map_init(&map);
    pacman_init(&pacman, 10, 10);
    for (int i = 0; i < GHOST_COUNT; i++) {
        ghost_init(&ghosts[i], GHOST_HOME_ROW[i], GHOST_HOME_COL[i]);
    }
    int frame = 0;
    int running = 1;
    int paused = 0;
    int previous_pause = 0;
    int invincible = 0;
    int quit = 0;
    int won = 0;
    while (running) {
        system("cls");
        Map display = map;
        for (int i = 0; i < GHOST_COUNT; i++) {
            ghost_draw(&ghosts[i], &display);
        }
        pacman_draw(&pacman, &display);
        map_draw(&display);
        set_color(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        printf("\nName: %s  Score: %d  Lives: %d\n", playerName, pacman.score, pacman.lives);
        if (paused) {
            printf("PAUSED - press P to continue, Q to quit\n");
        } else {
            printf("Move: WASD / Arrow keys   Pause: P   Quit: Q\n");
        }
        if (key_down('Q') || key_down(VK_ESCAPE)) {
            quit = 1;
            running = 0;
            break;
        }
        int pause_down = key_down('P');
        if (pause_down && !previous_pause) paused = !paused;
        previous_pause = pause_down;
        if (!paused) {
            int dr = 0, dc = 0;
            if (key_down('W') || key_down(VK_UP)) dr = -1;
            else if (key_down('S') || key_down(VK_DOWN)) dr = 1;
            else if (key_down('A') || key_down(VK_LEFT)) dc = -1;
            else if (key_down('D') || key_down(VK_RIGHT)) dc = 1;
            if (dr != 0 || dc != 0) {
                int nr = pacman.row + dr, nc = pacman.col + dc;
                if (nr >= 0 && nr < MAP_ROWS && nc >= 0 && nc < MAP_COLS && map.grid[nr][nc] != WALL) {
                    pacman.row = nr;
                    pacman.col = nc;
                    if (map_eat_dot(&map, nr, nc)) pacman.score += 10;
                }
            }
            if (map.dots.count == 0) {
                won = 1;
                running = 0;
                break;
            }
            if (frame % 2 == 0) {
                for (int i = 0; i < GHOST_COUNT; i++) {
                    ghost_move(&map, &ghosts[i], &pacman);
                }
            }
            if (invincible == 0) {
                int collision = 0;
                for (int i = 0; i < GHOST_COUNT; i++) {
                    if (ghosts[i].row == pacman.row && ghosts[i].col == pacman.col) {
                        collision = 1;
                        break;
                    }
                }
                if (collision) handle_collision(&pacman, ghosts, &invincible, &running);
            }
            if (invincible > 0) invincible--;
        }
        Sleep(120);
        frame++;
    }
    set_color(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    if (won) printf("\nYou Win!\n");
    else if (quit) printf("\nThanks for playing!\n");
    else printf("\nGame Over!\n");
    lb[3].score = pacman.score;
    leaderboard_ui(lb, 5);
    BinaryTreeNode* skillroot = BinaryTree_sample();
    binarytree_ui(skillroot);
    BinaryTree_free(skillroot);
    LinkedList_free(&map.dots);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
    return 0;
}
