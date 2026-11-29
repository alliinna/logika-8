#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <locale.h>
#include <time.h>
#include <queue>
using namespace std;

// ГЕНЕРАЦИЯ МАТРИЦЫ  
void generateMatrix(int* G, int n)
{
    for (int i = 0; i < n * n; i++)
        G[i] = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (rand() % 100 < 50)
            {
                G[i * n + j] = 1; 
                G[j * n + i] = 1;
            }
        }
    }
}

void printMatrix(int* G, int n)
{
    printf("Матрица смежности:\n    ");
    for (int j = 0; j < n; j++) printf("%2d ", j + 1);
    printf("\n");
    for (int i = 0; i < n; i++)
    {
        printf("%2d: ", i + 1);
        for (int j = 0; j < n; j++)
            printf("%2d ", G[i * n + j]);
        printf("\n");
    }
}

// СВОЯ ОЧЕРЕДЬ НА СПИСКЕ 
typedef struct QNode {
    int v;
    struct QNode* next;
} QNode;

typedef struct {
    QNode* head;
    QNode* tail;
} Queue;

void initQueue(Queue* q)
{
    q->head = NULL;
    q->tail = NULL;
}

bool isEmpty(Queue* q)
{
    return q->head == NULL;
}

void push(Queue* q, int v)
{
    QNode* p = (QNode*)malloc(sizeof(QNode));
    if (!p) { printf("Ошибка при распределении памяти\n"); exit(1); }
    p->v = v;
    p->next = NULL;

    if (q->head == NULL) {
        q->head = p;
        q->tail = p;
    }
    else {
        q->tail->next = p;
        q->tail = p;
    }
}

int front(Queue* q)
{
    return q->head->v;
}

void pop(Queue* q)
{
    QNode* p = q->head;
    q->head = q->head->next;
    if (q->head == NULL) q->tail = NULL;
    free(p);
}

void freeQueue(Queue* q)
{
    while (q->head) {
        QNode* p = q->head;
        q->head = q->head->next;
        free(p);
    }
    q->tail = NULL;
}

// BFS: std::queue 
void BFS_matrix_std(int* G, int n, int start)
{
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    if (!NUM) { printf("Ошибка при распределении памяти\n"); exit(1); }
    for (int i = 0; i < n; i++) NUM[i] = false;

    printf("BFS (матрица, std::queue) от вершины %d:  ", start + 1);

    queue<int> Q;
    Q.push(start);
    NUM[start] = true;

    while (!Q.empty())
    {
        int v = Q.front();
        Q.pop();
        printf("%d ", v + 1);

        for (int i = 0; i < n; i++)
        {
            if (G[v * n + i] == 1 && !NUM[i])
            {
                Q.push(i);
                NUM[i] = true;
            }
        }
    }
    printf("\n");
    free(NUM);
}

// BFS: своя очередь 
void BFS_matrix_my(int* G, int n, int start)
{
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    if (!NUM) { printf("Ошибка при распределении памяти\n"); exit(1); }
    for (int i = 0; i < n; i++) NUM[i] = false;

    printf("BFS (матрица, своя очередь) от вершины %d: ", start + 1);

    Queue q;
    initQueue(&q);
    push(&q, start);
    NUM[start] = true;

    while (!isEmpty(&q))
    {
        int v = front(&q);
        pop(&q);
        printf("%d ", v + 1);

        for (int i = 0; i < n; i++)
        {
            if (G[v * n + i] == 1 && !NUM[i])
            {
                push(&q, i);
                NUM[i] = true;
            }
        }
    }
    freeQueue(&q);
    printf("\n");
    free(NUM);
}

// СПИСКИ СМЕЖНОСТИ 
typedef struct Node {
    int v;
    struct Node* next;
} Node;

void addEdge(Node** adj, int u, int v)
{
    Node* p = (Node*)malloc(sizeof(Node));
    if (!p) { printf("Ошибка при распределении памяти\n"); exit(1); }
    p->v = v;
    p->next = NULL;

    if (adj[u] == NULL) adj[u] = p;
    else {
        Node* cur = adj[u];
        while (cur->next != NULL) cur = cur->next;
        cur->next = p;
    }
}

void buildAdjList(int* G, int n, Node** adj)
{
    for (int i = 0; i < n; i++) adj[i] = NULL;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (G[i * n + j] == 1)
                addEdge(adj, i, j);
}

void printAdjList(Node** adj, int n)
{
    printf("Список смежности:\n");
    for (int i = 0; i < n; i++)
    {
        printf("%2d: ", i + 1);
        Node* p = adj[i];
        while (p) { printf("- %d ", p->v + 1); p = p->next; }
        printf("\n");
    }
}

void freeAdjList(Node** adj, int n)
{
    for (int i = 0; i < n; i++)
    {
        Node* p = adj[i];
        while (p) { Node* t = p->next; free(p); p = t; }
        adj[i] = NULL;
    }
}

// BFS по спискам смежности — std::queue
void BFS_adjList(Node** adj, int n, int start)
{
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    if (!NUM) { printf("Ошибка при распределении памяти\n"); exit(1); }
    for (int i = 0; i < n; i++) NUM[i] = false;

    printf("BFS (списки смежности, std::queue) от вершины %d: ", start + 1);

    queue<int> Q;
    Q.push(start);
    NUM[start] = true;

    while (!Q.empty())
    {
        int v = Q.front();
        Q.pop();
        printf("%d ", v + 1);

        for (Node* p = adj[v]; p; p = p->next)
        {
            if (!NUM[p->v])
            {
                Q.push(p->v);
                NUM[p->v] = true;
            }
        }
    }
    printf("\n");
    free(NUM);
}

// BFS по спискам смежности — СВОЯ очередь
void BFS_adjList_my(Node** adj, int n, int start)
{
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    if (!NUM) { printf("Ошибка при распределении памяти\n"); exit(1); }
    for (int i = 0; i < n; i++) NUM[i] = false;

    printf("BFS (списки смежности, своя очередь) от вершины %d: ", start + 1);

    Queue q;
    initQueue(&q);
    push(&q, start);
    NUM[start] = true;

    while (!isEmpty(&q))
    {
        int v = front(&q);
        pop(&q);
        printf("%d ", v + 1);

        for (Node* p = adj[v]; p; p = p->next)
        {
            if (!NUM[p->v])
            {
                push(&q, p->v);
                NUM[p->v] = true;
            }
        }
    }
    freeQueue(&q);
    printf("\n");
    free(NUM);
}

// ЗАМЕР ВРЕМЕНИ

double timeBFS_std_print(int* G, int n, int start)
{
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    for (int i = 0; i < n; i++) NUM[i] = false;

    clock_t t1 = clock();
    queue<int> Q;
    Q.push(start);
    NUM[start] = true;
    while (!Q.empty()) {
        int v = Q.front(); Q.pop();
        for (int i = 0; i < n; i++)
            if (G[v * n + i] == 1 && !NUM[i]) { Q.push(i); NUM[i] = true; }
    }
    clock_t t2 = clock();
    free(NUM);
    return (double)(t2 - t1) / CLOCKS_PER_SEC * 1000000.0;
}

double timeBFS_my_print(int* G, int n, int start)
{
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    for (int i = 0; i < n; i++) NUM[i] = false;

    clock_t t1 = clock();
    Queue q;
    initQueue(&q);
    push(&q, start);
    NUM[start] = true;
    while (!isEmpty(&q)) {
        int v = front(&q); pop(&q);
        for (int i = 0; i < n; i++)
            if (G[v * n + i] == 1 && !NUM[i]) { push(&q, i); NUM[i] = true; }
    }
    freeQueue(&q);
    clock_t t2 = clock();
    free(NUM);
    return (double)(t2 - t1) / CLOCKS_PER_SEC * 1000000.0;
}

// замер для списков смежности std::queue
double timeBFS_adjList_std(Node** adj, int n, int start)
{
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    for (int i = 0; i < n; i++) NUM[i] = false;

    clock_t t1 = clock();
    queue<int> Q;
    Q.push(start);
    NUM[start] = true;
    while (!Q.empty()) {
        int v = Q.front(); Q.pop();
        for (Node* p = adj[v]; p; p = p->next)
            if (!NUM[p->v]) { Q.push(p->v); NUM[p->v] = true; }
    }
    clock_t t2 = clock();
    free(NUM);
    return (double)(t2 - t1) / CLOCKS_PER_SEC * 1000000.0;
}

// замер для списков смежности своя очередь
double timeBFS_adjList_my(Node** adj, int n, int start)
{
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    for (int i = 0; i < n; i++) NUM[i] = false;

    clock_t t1 = clock();
    Queue q;
    initQueue(&q);
    push(&q, start);
    NUM[start] = true;
    while (!isEmpty(&q)) {
        int v = front(&q); pop(&q);
        for (Node* p = adj[v]; p; p = p->next)
            if (!NUM[p->v]) { push(&q, p->v); NUM[p->v] = true; }
    }
    freeQueue(&q);
    clock_t t2 = clock();
    free(NUM);
    return (double)(t2 - t1) / CLOCKS_PER_SEC * 1000000.0;
}

void testTime(int* G, int n, Node** adj, int startStd, int startMy, int startAdj)
{
    printf("\n");
    printf("Оценка времени работы (на вашем графе, n=%d):\n", n);
    printf("\n");

    double t1 = timeBFS_std_print(G, n, startStd);
    printf("матрица смежности (std::queue): %.6f мс\n", t1);

    double t2 = timeBFS_my_print(G, n, startMy);
    printf("матрица смежности (своя очередь): %.6f мс\n", t2);

    double t3 = timeBFS_adjList_std(adj, n, startAdj);
    printf("список смежности (std::queue): %.6f мс\n", t3);

    double t4 = timeBFS_adjList_my(adj, n, startAdj);
    printf("список смежности (своя очередь): %.6f мс\n", t4);
}

int main(void)
{
    setlocale(LC_ALL, "");
    srand((unsigned)time(NULL));

    int n;
    printf("Введите количество вершин: ");
    if (scanf_s("%d", &n) != 1 || n < 2)
    {
        printf("Некорректный размер.\n");
        return 1;
    }

    int* G = (int*)calloc(n * n, sizeof(int));
    if (!G) { printf("Ошибка при распределении памяти\n"); return 1; }

    Node** adj = (Node**)malloc(n * sizeof(Node*));
    if (!adj) { printf("Ошибка при распределении памяти\n"); free(G); return 1; }

    generateMatrix(G, n);
    printMatrix(G, n);

    buildAdjList(G, n, adj);
    printf("\n");
    printAdjList(adj, n);
    printf("\n");

    int startStd, startMy, startAdj;

    printf("Введите начальную вершину для BFS (std::queue, матрица) [1..%d]: ", n);
    if (scanf_s("%d", &startStd) != 1 || startStd < 1 || startStd > n)
    {
        printf("Некорректно, берём 1.\n");
        startStd = 1;
    }

    printf("Введите начальную вершину для BFS (своя очередь, матрица) [1..%d]: ", n);
    if (scanf_s("%d", &startMy) != 1 || startMy < 1 || startMy > n)
    {
        printf("Некорректно, берём 1.\n");
        startMy = 1;
    }

    printf("Введите начальную вершину для BFS (списки смежности) [1..%d]: ", n);
    if (scanf_s("%d", &startAdj) != 1 || startAdj < 1 || startAdj > n)
    {
        printf("Некорректно, берём 1.\n");
        startAdj = 1;
    }
    printf("\n");

    BFS_matrix_std(G, n, startStd - 1);
    BFS_matrix_my(G, n, startMy - 1);

    BFS_adjList(adj, n, startAdj - 1);
    BFS_adjList_my(adj, n, startAdj - 1);

    testTime(G, n, adj, startStd - 1, startMy - 1, startAdj - 1);

    freeAdjList(adj, n);
    free(adj);
    free(G);

    return 0;
}

//НАЧАЛЬНЫЕ ВЕРШИНЫ СПРАШИВАТЬ У ПОЛЬЗОВАТЕЛЯ ПОСЛЕ ВЫВОДА СПИСКА СМЕЖНОСТИ
//bfs ВЫВОДОТ У СПЕКА СМЕЖНОСТИ СТАНДАРТНОЙ ОЧЕРЕДИ И СВОЕЙ
//ВРЕМЯ ПОДСЧИТЫВАЕТСЯ НА ПРИМЕРЕ ВЫВОДА BFS КАК В 7