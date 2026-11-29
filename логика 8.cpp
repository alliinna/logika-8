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

//пустая очередь
void initQueue(Queue* q)
{
    q->head = NULL;
    q->tail = NULL;
}

//если очередь пуста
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

    if (q->head == NULL) { //очередь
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

// BFS: queue
void BFS_matrix_std(int* G, int n)
{
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    if (!NUM) { printf("Ошибка при распределении памяти\n"); exit(1); }
    for (int i = 0; i < n; i++) NUM[i] = false;

    printf("BFS (матрица, std::queue):  ");

    for (int start = 0; start < n; start++)
    {
        if (NUM[start]) continue;

        queue<int> Q; //пустая очередь
        Q.push(start);
        NUM[start] = true; //помечаем как посещенную 

        while (!Q.empty())
        {
            int v = Q.front();
            Q.pop();
            printf("%d ", v + 1);

            for (int i = 0; i < n; i++)
            {
                if (G[v * n + i] == 1 && !NUM[i]) //сосед не обработан
                {
                    Q.push(i);
                    NUM[i] = true;
                }
            }
        }
    }
    printf("\n");
    free(NUM);
}

// BFS: своя очередь 
void BFS_matrix_my(int* G, int n)
{
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    if (!NUM) { printf("Ошибка при распределении памяти\n"); exit(1); }
    for (int i = 0; i < n; i++) NUM[i] = false;

    printf("BFS (матрица, своя очередь): ");

    for (int start = 0; start < n; start++)
    {
        if (NUM[start]) continue;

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
    }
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

void BFS_adjList(Node** adj, int n)
{
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    if (!NUM) { printf("Ошибка при распределении памяти\n"); exit(1); }
    for (int i = 0; i < n; i++) NUM[i] = false;

    printf("BFS (списки смежности):      ");

    for (int start = 0; start < n; start++)
    {
        if (NUM[start]) continue;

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
    }
    printf("\n");
    free(NUM);
}

// ЗАМЕР ВРЕМЕНИ 
double timeBFS_std(int* G, int n)
{
    clock_t t1 = clock();
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    for (int i = 0; i < n; i++) NUM[i] = false;

    queue<int> Q;
    Q.push(0);
    NUM[0] = true;
    while (!Q.empty()) {
        int v = Q.front(); Q.pop();
        for (int i = 0; i < n; i++)
            if (G[v * n + i] == 1 && !NUM[i]) { Q.push(i); NUM[i] = true; }
    }
    free(NUM);
    clock_t t2 = clock();
    return (double)(t2 - t1) / CLOCKS_PER_SEC * 1000.0;
}

double timeBFS_my(int* G, int n)
{
    clock_t t1 = clock();
    bool* NUM = (bool*)malloc(n * sizeof(bool));
    for (int i = 0; i < n; i++) NUM[i] = false;

    Queue q;
    initQueue(&q);
    push(&q, 0);
    NUM[0] = true;
    while (!isEmpty(&q)) {
        int v = front(&q); pop(&q);
        for (int i = 0; i < n; i++)
            if (G[v * n + i] == 1 && !NUM[i]) { push(&q, i); NUM[i] = true; }
    }
    freeQueue(&q);
    free(NUM);
    clock_t t2 = clock();
    return (double)(t2 - t1) / CLOCKS_PER_SEC * 1000.0;
}

void testTime()
{
    printf("\n");
    printf("\n            Оценка времени работы \n");
    printf("\n ------------------------------------------- \n");
    printf("    n  | std::queue (мс) | своя очередь (мс)\n");

    int sizes[] = { 100, 200, 500, 1000 };
    for (int k = 0; k < 4; k++)
    {
        int n = sizes[k];
        int* G = (int*)calloc(n * n, sizeof(int));
        generateMatrix(G, n);

        double t1 = timeBFS_std(G, n);
        double t2 = timeBFS_my(G, n);

        printf("%6d | %15.3f | %17.3f\n", n, t1, t2);
        free(G);
    }
}

// MAIN 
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

    BFS_matrix_std(G, n);
    BFS_matrix_my(G, n);
    BFS_adjList(adj, n);

    testTime();

    freeAdjList(adj, n);
    free(adj);
    free(G);

    return 0;
}

//НАЧАЛЬНЫЕ ВЕРШИНЫ СПРАШИВАТЬ У ПОЛЬЗОВАТЕЛЯ ПОСЛЕ ВЫВОДА СПИСКА СМЕЖНОСТИ
//bfs ВЫВОДОТ У СПЕКА СМЕЖНОСТИ СТАНДАРТНОЙ ОЧЕРЕДИ И СВОЕЙ
//ВРЕМЯ ПОДСЧИТЫВАЕТСЯ НА ПРИМЕРЕ ВЫВОДА BFS КАК В 7