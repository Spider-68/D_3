#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <limits.h>

#define MAX_V 20
#define MAX_E 50

const char* default_names[10] = {
    "", "Офіс", "Пункт 1", "Пункт 2", "Пункт 3",
    "Пункт 4", "Пункт 5", "Пункт 6", "Пункт 7", "Пункт 8"
};

int getValidInt(const char* prompt, int min, int max) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf_s("%d", &value) != 1) {
            printf("  [Помилка] Потрібно ввести ціле число! Спробуйте ще раз.\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }
        else if (value < min || value > max) {
            printf("  [Помилка] Число має бути в межах від %d до %d! Спробуйте ще раз.\n", min, max);
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }
        else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            return value;
        }
    }
}

void getVertexName(int index, char* buffer, size_t size) {
    if (index >= 1 && index <= 9) {
        sprintf_s(buffer, size, "%s", default_names[index]);
    }
    else {
        sprintf_s(buffer, size, "Пункт %d", index - 1);
    }
}

void printAdjacencyMatrix(int n, int A[MAX_V][MAX_V]) {
    printf("\n--- Матриця суміжності A (%dx%d) ---\n    ", n, n);
    for (int j = 1; j <= n; j++) printf("%3d", j);
    printf("\n");
    for (int i = 1; i <= n; i++) {
        printf("%2d |", i);
        for (int j = 1; j <= n; j++) {
            printf("%3d", A[i][j]);
        }
        printf("\n");
    }
}

int isGraphConnected(int n, int A[MAX_V][MAX_V], int visited[MAX_V]) {
    for (int i = 1; i <= n; i++) visited[i] = 0;

    int queue[MAX_V], head = 0, tail = 0;
    visited[1] = 1;
    queue[tail++] = 1;
    int count = 1;

    while (head < tail) {
        int u = queue[head++];
        for (int v = 1; v <= n; v++) {
            if (A[u][v] > 0 && !visited[v]) {
                visited[v] = 1;
                queue[tail++] = v;
                count++;
            }
        }
    }
    return (count == n);
}

void dfsTraversal(
    int u, int n, int A[MAX_V][MAX_V],
    int visited[MAX_V], int dfs_num[MAX_V], int parent[MAX_V],
    int depth[MAX_V], int* timer, int order[MAX_V], int* order_cnt
) {
    visited[u] = 1;
    (*timer)++;
    dfs_num[u] = *timer;
    order[(*order_cnt)++] = u;

    for (int v = 1; v <= n; v++) {
        if (A[u][v] > 0 && !visited[v]) {
            parent[v] = u;
            depth[v] = depth[u] + 1;
            dfsTraversal(v, n, A, visited, dfs_num, parent, depth, timer, order, order_cnt);
        }
    }
}

void findCyclesFromOffice(
    int curr, int start, int n, int A[MAX_V][MAX_V],
    int visited[MAX_V], int path[MAX_V], int path_len, int* cycle_count
) {
    char name_buf[32];

    for (int next = 1; next <= n; next++) {
        if (A[curr][next] > 0) {
            if (next == start && path_len >= 3) {
                if (path[1] < path[path_len - 1]) {
                    (*cycle_count)++;
                    printf("  Маршрут #%d (довжина %d): ", *cycle_count, path_len);
                    for (int i = 0; i < path_len; i++) {
                        getVertexName(path[i], name_buf, sizeof(name_buf));
                        printf("%s (v%d) -> ", name_buf, path[i]);
                    }
                    getVertexName(start, name_buf, sizeof(name_buf));
                    printf("%s (v%d)\n", name_buf, start);
                }
            }
            else if (!visited[next] && next != start) {
                visited[next] = 1;
                path[path_len] = next;
                findCyclesFromOffice(next, start, n, A, visited, path, path_len + 1, cycle_count);
                visited[next] = 0;
            }
        }
    }
}

void tarjanDFS(
    int u, int p, int n, int A[MAX_V][MAX_V],
    int visited[MAX_V], int tin[MAX_V], int low[MAX_V],
    int is_ap[MAX_V], int bridges[MAX_E][2], int* bridge_cnt, int* timer
) {
    visited[u] = 1;
    tin[u] = low[u] = ++(*timer);
    int children = 0;

    for (int v = 1; v <= n; v++) {
        if (A[u][v] == 0 || v == p) continue;

        if (visited[v]) {
            if (tin[v] < low[u]) low[u] = tin[v];
        }
        else {
            children++;
            tarjanDFS(v, u, n, A, visited, tin, low, is_ap, bridges, bridge_cnt, timer);
            if (low[v] < low[u]) low[u] = low[v];

            if (p != -1 && low[v] >= tin[u]) {
                is_ap[u] = 1;
            }

            if (low[v] > tin[u]) {
                bridges[*bridge_cnt][0] = u;
                bridges[*bridge_cnt][1] = v;
                (*bridge_cnt)++;
            }
        }
    }

    if (p == -1 && children > 1) {
        is_ap[u] = 1;
    }
}

void analyzeDFS(int n, int A[MAX_V][MAX_V]) {
    char name_buf[32], name_buf2[32];

    printf("\n--- Аналіз мережі на основі пошуку в глибину (DFS), порядок |V| = %d ---\n", n);

    int visited[MAX_V] = { 0 };
    int dfs_num[MAX_V] = { 0 };
    int parent[MAX_V] = { 0 };
    int depth[MAX_V] = { 0 };
    int order[MAX_V] = { 0 };
    int timer = 0, order_cnt = 0;

    dfsTraversal(1, n, A, visited, dfs_num, parent, depth, &timer, order, &order_cnt);

    printf("\n1) Шлях між Офісом та найвіддаленішими Пунктами (за DFS) та ізольовані вузли:\n");
    int max_depth = -1;
    for (int i = 1; i <= n; i++) {
        if (visited[i] && depth[i] > max_depth) {
            max_depth = depth[i];
        }
    }

    for (int i = 1; i <= n; i++) {
        if (visited[i] && depth[i] == max_depth) {
            getVertexName(i, name_buf, sizeof(name_buf));
            printf("  Найвіддаленіший пункт: %s (v%d), довжина шляху = %d переміщень\n  Маршрут: ",
                name_buf, i, max_depth);

            int stack_path[MAX_V], len = 0, curr = i;
            while (curr != 0) {
                stack_path[len++] = curr;
                curr = parent[curr];
            }
            for (int k = len - 1; k >= 0; k--) {
                getVertexName(stack_path[k], name_buf2, sizeof(name_buf2));
                printf("%s (v%d)%s", name_buf2, stack_path[k], (k > 0) ? " -> " : "\n");
            }
        }
    }

    int found = 0;
    printf("  Ізольовані пункти (відрізані від Офісу): ");
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            getVertexName(i, name_buf, sizeof(name_buf));
            printf("%s (v%d) ", name_buf, i);
            found = 1;
        }
    }
    if (!found) printf("відсутні");
    printf("\n");

    printf("\n2) Замкнені кругові маршрути кур'єра з Офісу (прості цикли через v1):\n");
    int cycle_vis[MAX_V] = { 0 };
    int cycle_path[MAX_V] = { 0 };
    int cycle_count = 0;
    cycle_vis[1] = 1;
    cycle_path[0] = 1;
    findCyclesFromOffice(1, 1, n, A, cycle_vis, cycle_path, 1, &cycle_count);
    if (cycle_count == 0) {
        printf("  Замкнених маршрутів через Офіс не знайдено.\n");
    }
    else {
        printf("  Усього знайдено унікальних кругових маршрутів: %d\n", cycle_count);
    }

    printf("\n3) Повний обхід мережі для інспекції (послідовність та номери DFS):\n  Порядок: ");
    for (int i = 0; i < order_cnt; i++) {
        getVertexName(order[i], name_buf, sizeof(name_buf));
        printf("%s (v%d, DFS=%d)%s", name_buf, order[i], dfs_num[order[i]], (i < order_cnt - 1) ? " -> " : "\n");
    }
    printf("  Ребра дерева DFS: ");
    int first_edge = 1;
    for (int i = 0; i < order_cnt; i++) {
        int v = order[i];
        if (parent[v] != 0) {
            if (!first_edge) printf(", ");
            printf("(v%d, v%d)", parent[v], v);
            first_edge = 0;
        }
    }
    printf("\n");
    if (order_cnt < n) {
        printf("  Увага: інспекція з Офісу охопила %d з %d пунктів (граф незв'язний).\n", order_cnt, n);
    }

    printf("\n4) Аналіз критичних точок відмови (точки зчленування та мости):\n");
    int t_vis[MAX_V] = { 0 };
    int tin[MAX_V] = { 0 }, low[MAX_V] = { 0 };
    int is_ap[MAX_V] = { 0 };
    int bridges[MAX_E][2];
    int bridge_cnt = 0, t_timer = 0;

    for (int i = 1; i <= n; i++) {
        if (!t_vis[i]) {
            tarjanDFS(i, -1, n, A, t_vis, tin, low, is_ap, bridges, &bridge_cnt, &t_timer);
        }
    }

    printf("  Критичні пункти (точки зчленування): ");
    found = 0;
    for (int i = 1; i <= n; i++) {
        if (is_ap[i]) {
            getVertexName(i, name_buf, sizeof(name_buf));
            printf("%s (v%d) ", name_buf, i);
            found = 1;
        }
    }
    if (!found) printf("немає");
    printf("\n");

    printf("  Критичні дороги (мости): ");
    if (bridge_cnt == 0) {
        printf("немає\n");
    }
    else {
        for (int i = 0; i < bridge_cnt; i++) {
            getVertexName(bridges[i][0], name_buf, sizeof(name_buf));
            getVertexName(bridges[i][1], name_buf2, sizeof(name_buf2));
            printf("%s (v%d) -- %s (v%d)%s",
                name_buf, bridges[i][0], name_buf2, bridges[i][1],
                (i < bridge_cnt - 1) ? "; " : "\n");
        }
    }
}

void analyzeBFS(int n, int A[MAX_V][MAX_V]) {
    char name_buf[32], name_buf2[32];

    printf("\n--- Аналіз мережі на основі пошуку в ширину (BFS), порядок |V| = %d ---\n", n);

    int bfs_num[MAX_V] = { 0 };
    int dist[MAX_V];
    int parent[MAX_V] = { 0 };
    int pop_order[MAX_V] = { 0 };
    int pop_cnt = 0;

    for (int i = 1; i <= n; i++) dist[i] = -1;

    int queue[MAX_V];
    int head = 0, tail = 0;
    int counter = 1;

    bfs_num[1] = counter++;
    dist[1] = 0;
    queue[tail++] = 1;

    while (head < tail) {
        int u = queue[head++];
        pop_order[pop_cnt++] = u;

        for (int v = 1; v <= n; v++) {
            if (A[u][v] > 0 && bfs_num[v] == 0) {
                bfs_num[v] = counter++;
                dist[v] = dist[u] + 1;
                parent[v] = u;
                queue[tail++] = v;
            }
        }
    }

    printf("\n1) Найкоротші шляхи за кількістю зупинок від Офісу:\n");
    int max_radius = 0;
    for (int i = 2; i <= n; i++) {
        getVertexName(i, name_buf, sizeof(name_buf));
        if (dist[i] == -1) {
            printf("  Офіс (v1) -> %s (v%d): шлях відсутній (ізольований пункт)\n", name_buf, i);
        }
        else {
            if (dist[i] > max_radius) max_radius = dist[i];
            printf("  Офіс (v1) -> %s (v%d) [переміщень = %d, проміжних точок = %d]: ",
                name_buf, i, dist[i], dist[i] - 1);

            int path[MAX_V], len = 0, curr = i;
            while (curr != 0) {
                path[len++] = curr;
                curr = parent[curr];
            }
            for (int k = len - 1; k >= 0; k--) {
                getVertexName(path[k], name_buf2, sizeof(name_buf2));
                printf("%s (v%d)%s", name_buf2, path[k], (k > 0) ? " -> " : "\n");
            }
        }
    }

    printf("\n2) Радіуси покриття навколо Офісу для планування швидких доставок:\n");
    for (int r = 0; r <= max_radius; r++) {
        printf("  Радіус R = %d (%d кроків): ", r, r);
        for (int i = 1; i <= n; i++) {
            if (dist[i] == r) {
                getVertexName(i, name_buf, sizeof(name_buf));
                printf("%s (v%d) ", name_buf, i);
            }
        }
        printf("\n");
    }
    printf("  Максимальний радіус охоплення зв'язної частини: %d\n", max_radius);

    printf("\n3) Покрокове поширення замовлень із Офісу (робота черги BFS):\n");
    printf("  Крок 0: у чергу додано Офіс (v1), присвоєно BFS(v1) = 1\n");
    for (int idx = 0; idx < pop_cnt; idx++) {
        int u = pop_order[idx];
        getVertexName(u, name_buf, sizeof(name_buf));
        printf("  Крок %d: вилучено з черги %s (v%d, рівень %d) -> відкрито: ",
            idx + 1, name_buf, u, dist[u]);

        int discovered = 0;
        for (int v = 1; v <= n; v++) {
            if (parent[v] == u) {
                getVertexName(v, name_buf2, sizeof(name_buf2));
                printf("%s (v%d, BFS=%d) ", name_buf2, v, bfs_num[v]);
                discovered = 1;
            }
        }
        if (!discovered) printf("нових суміжних пунктів немає");
        printf("\n");
    }
}

int main() {
    SetConsoleOutputCP(65001);

    int n, m;
    int A[MAX_V][MAX_V] = { 0 };
    int visited[MAX_V] = { 0 };
    char name_buf[32], name_buf2[32];

    char prompt_n[128], prompt_m[128];

    sprintf_s(prompt_n, sizeof(prompt_n),
        "Введіть порядок графа |V| = n (від 1 до %d): ", MAX_V - 1);

    sprintf_s(prompt_m, sizeof(prompt_m),
        "Введіть кількість ребер |E| = m (від 1 до %d): ", MAX_E - 1);

    n = getValidInt(prompt_n, 1, MAX_V - 1);
    m = getValidInt(prompt_m, 1, MAX_E - 1);

    char prompt_u[128], prompt_v[128];

    sprintf_s(prompt_u, sizeof(prompt_u),
        "  Введіть початкову вершину (1..%d): ", n);

    sprintf_s(prompt_v, sizeof(prompt_v),
        "  Введіть кінцеву вершину (1..%d): ", n);

    for (int e = 1; e <= m; e++) {
        printf("\nРебро e%d:\n", e);

        int u = getValidInt(prompt_u, 1, n);
        int v = getValidInt(prompt_v, 1, n);

        if (u == v) {
            A[u][u] = 1;
        }
        else {
            A[u][v] = 1;
            A[v][u] = 1;
        }
    }

    printf("\n--- Дослідження базового графа G = (V, E) ---\n");
    printAdjacencyMatrix(n, A);

    if (isGraphConnected(n, A, visited)) {
        printf("\nПеревірка зв'язності: базовий граф є зв'язним.\n");
        analyzeDFS(n, A);
        analyzeBFS(n, A);
    }
    else {
        printf("\nПеревірка зв'язності: порушено зв'язність базового графа!\n");
        printf("Ізольовані від Офісу пункти: ");
        for (int i = 1; i <= n; i++) {
            if (!visited[i]) {
                getVertexName(i, name_buf, sizeof(name_buf));
                printf("%s (v%d) ", name_buf, i);
            }
        }
        printf("\n");

        analyzeDFS(n, A);
        analyzeBFS(n, A);

        printf("\n--- Модифікація графа для забезпечення зв'язності ---\n");
        printf("Додаткова умова: з'єднання ізольованих пунктів прямою дорогою з основною мережею.\n");

        while (!isGraphConnected(n, A, visited)) {
            int iso_v = -1;
            for (int i = 1; i <= n; i++) {
                if (!visited[i]) {
                    iso_v = i;
                    break;
                }
            }

            getVertexName(iso_v, name_buf, sizeof(name_buf));
            printf("\nНеобхідно підключити %s (v%d) до зв'язної частини мережі.\n", name_buf, iso_v);

            char prompt_connect[256];
            sprintf_s(prompt_connect, sizeof(prompt_connect),
                "  Введіть номер вершини зі зв'язної мережі для з'єднання з v%d (1..%d): ", iso_v, n);

            int target_v = getValidInt(prompt_connect, 1, n);

            if (target_v == iso_v || !visited[target_v]) {
                printf("  [Помилка] Обрана вершина також не з'єднана з Офісом! Спробуйте ще раз.\n");
            }
            else {
                A[iso_v][target_v] = 1;
                A[target_v][iso_v] = 1;
                getVertexName(target_v, name_buf2, sizeof(name_buf2));
                printf("  Додано ребро: %s (v%d) -- %s (v%d)\n", name_buf2, target_v, name_buf, iso_v);
            }
        }

        printf("\n--- Дослідження модифікованого зв'язного графа ---\n");
        printAdjacencyMatrix(n, A);
        analyzeDFS(n, A);
        analyzeBFS(n, A);
    }

    return 0;
}