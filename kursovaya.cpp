#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

#define INF 1000000000
#define MAX 100

#ifdef _WIN32
#define CLEAR_SCREEN "cls"
#else
#define CLEAR_SCREEN "clear"
#endif

typedef struct {
    int v, w, d, max_w;
    int** m;
} Graph;

void print_title_page() {
    printf("\n");
    printf("**************************************************\n");
    printf("*                                                *\n");
    printf("*      КУРСОВАЯ РАБОТА ПО ТЕМЕ:                 *\n");
    printf("*      \"РЕАЛИЗАЦИЯ АЛГОРИТМА ФЛОЙДА\"            *\n");
    printf("*                                                *\n");
    printf("**************************************************\n");
    printf("\n");
    printf("Выполнил:\n");
    printf("студент группы 24ВBB1\n");
    printf("Слюняев А.С.\n");
    printf("\n");
    printf("Принял:\n");
    printf("к.т.н., доцент Юрова О.В.\n");
    printf("\n");
    printf("Пенза – 2025\n");
    printf("\n");
    printf("==================================================\n");
    printf("\n");
}

void clear_screen() {
    system(CLEAR_SCREEN);
}

Graph* create_graph(int v, int w, int d, int max_w) {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    g->v = v; g->w = w; g->d = d; g->max_w = max_w;
    g->m = (int**)malloc(v * sizeof(int*));
    for (int i = 0; i < v; i++) {
        g->m[i] = (int*)malloc(v * sizeof(int));
        for (int j = 0; j < v; j++)
            g->m[i][j] = (i == j) ? 0 : INF;
    }
    return g;
}

void free_graph(Graph* g) {
    if (!g) return;
    for (int i = 0; i < g->v; i++) free(g->m[i]);
    free(g->m); free(g);
}

void generate_graph(Graph* g) {
    srand((unsigned)time(NULL));
    for (int i = 0; i < g->v; i++) {
        for (int j = 0; j < g->v; j++) {
            if (i == j) continue;
            if (rand() % 100 < 70) {
                g->m[i][j] = g->w ? (rand() % g->max_w) + 1 : 1;
                if (!g->d) g->m[j][i] = g->m[i][j];
            }
            else {
                g->m[i][j] = INF;
                if (!g->d) g->m[j][i] = INF;
            }
        }
    }
}

void show_graph(Graph* g, int full) {
    if (!g) { printf("Граф не создан!\n"); return; }

    printf("\n=== Матрица смежности ===\n");
    printf("Вершин: %d, %s, %s\n", g->v,
        g->w ? "взвешенный" : "невзвешенный",
        g->d ? "ориентированный" : "неориентированный");

    if (g->v > 15 && !full) {
        printf("Граф большой. Вывести полностью? (1-да/0-нет): ");
        scanf("%d", &full);
        while (getchar() != '\n');
    }

    int limit = full ? g->v : (g->v > 15 ? 15 : g->v);

    printf("    ");
    for (int j = 0; j < limit; j++) printf("  %2d", j);
    if (limit < g->v) printf(" ...");
    printf("\n");

    for (int i = 0; i < limit; i++) {
        printf("%2d: ", i);
        for (int j = 0; j < limit; j++)
            printf(g->m[i][j] == INF ? "   0" : "  %2d", g->m[i][j]);
        if (limit < g->v) printf(" ...");
        printf("\n");
    }

    if (limit < g->v) printf("\n(показано %d из %d вершин)\n", limit, g->v);
}

int count_numbers(char* line) {
    int count = 0;
    char* p = line;
    while (*p) {
        while (*p && (*p < '0' || *p > '9') && *p != '-') p++;
        if (*p) count++;
        while (*p && ((*p >= '0' && *p <= '9') || *p == '-')) p++;
    }
    return count;
}

// Основная функция загрузки графа из файла с обработкой различных форматов
Graph* load_from_file(const char* name) {
    char fname[MAX];
    strcpy(fname, name);
    if (strlen(fname) < 4 || strcmp(fname + strlen(fname) - 4, ".txt") != 0)
        strcat(fname, ".txt");

    FILE* file = fopen(fname, "r");
    if (!file) {
        printf("Ошибка открытия файла: %s\n", fname);
        return NULL;
    }

    char line[1024];
    int vertices = 0, row = 0;
    int** temp = NULL;

    int lines_count = 0;
    while (fgets(line, sizeof(line), file)) {
        int nums_in_line = count_numbers(line);
        if (nums_in_line > 0) {
            lines_count++;
            if (vertices == 0) {
                vertices = nums_in_line;
            }
        }
    }

    if (vertices <= 0 || lines_count <= 0) {
        fclose(file);
        printf("Не удалось определить матрицу в файле\n");
        return NULL;
    }

    rewind(file);
    temp = (int**)malloc(vertices * sizeof(int*));
    for (int i = 0; i < vertices; i++)
        temp[i] = (int*)calloc(vertices, sizeof(int));

    while (fgets(line, sizeof(line), file) && row < vertices) {
        if (strlen(line) == 0 || (strlen(line) == 1 && line[0] == '\n'))
            continue;

        int col = 0;
        char* p = line;

        while (*p && (*p == ' ' || *p == '\t')) p++;

        if (*p >= '0' && *p <= '9') {
            while (*p && *p >= '0' && *p <= '9') p++;
            if (*p == ':') {
                p++;
                while (*p && (*p == ' ' || *p == '\t')) p++;
            }
            else {
                p = line;
                while (*p && (*p == ' ' || *p == '\t')) p++;
            }
        }

        while (*p && col < vertices) {
            while (*p && (*p < '0' || *p > '9') && *p != '-') p++;

            if (*p) {
                temp[row][col] = atoi(p);
                col++;
                while (*p && ((*p >= '0' && *p <= '9') || *p == '-')) p++;
            }
        }

        while (col < vertices) {
            temp[row][col] = 0;
            col++;
        }

        row++;
    }

    fclose(file);

    if (row != vertices) {
        printf("Предупреждение: прочитано %d строк, ожидалось %d\n", row, vertices);
        vertices = row;
    }

    Graph* graph = create_graph(vertices, 1, 1, 100);
    int symmetric = 1, weighted = 0, max_weight = 1;

    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (temp[i][j] == 0 && i != j) {
                graph->m[i][j] = INF;
            }
            else {
                graph->m[i][j] = temp[i][j];
                if (temp[i][j] > max_weight) max_weight = temp[i][j];
                if (temp[i][j] != 0 && temp[i][j] != 1) weighted = 1;
            }

            if (graph->m[i][j] != graph->m[j][i]) symmetric = 0;
        }
    }

    for (int i = 0; i < vertices; i++) free(temp[i]);
    free(temp);

    graph->w = weighted;
    graph->d = !symmetric;
    graph->max_w = max_weight;

    printf("\nГраф загружен из файла: %s\n", fname);
    printf("Вершин: %d, %s, %s\n",
        vertices,
        weighted ? "взвешенный" : "невзвешенный",
        symmetric ? "неориентированный" : "ориентированный");

    return graph;
}

void save_graph(Graph* g, const char* name) {
    char fname[MAX];
    sprintf(fname, "%s.txt", name);
    FILE* file = fopen(fname, "w");
    if (!file) {
        printf("Ошибка создания файла!\n");
        return;
    }

    fprintf(file, "   ");
    for (int j = 0; j < g->v; j++)
        fprintf(file, " %2d", j);
    fprintf(file, "\n");

    for (int i = 0; i < g->v; i++) {
        fprintf(file, "%2d: ", i);
        for (int j = 0; j < g->v; j++) {
            if (g->m[i][j] == INF)
                fprintf(file, "  0");
            else
                fprintf(file, " %2d", g->m[i][j]);
        }
        fprintf(file, "\n");
    }

    fclose(file);
    printf("Граф сохранен в файл: %s\n", fname);
}

// Реализация алгоритма Флойда-Уоршелла для поиска кратчайших путей
void floyd_algorithm(Graph* g, int*** result) {
    *result = (int**)malloc(g->v * sizeof(int*));
    for (int i = 0; i < g->v; i++) {
        (*result)[i] = (int*)malloc(g->v * sizeof(int));
        for (int j = 0; j < g->v; j++)
            (*result)[i][j] = g->m[i][j];
    }

    for (int k = 0; k < g->v; k++)
        for (int i = 0; i < g->v; i++)
            for (int j = 0; j < g->v; j++)
                if ((*result)[i][k] != INF && (*result)[k][j] != INF &&
                    (*result)[i][k] + (*result)[k][j] < (*result)[i][j])
                    (*result)[i][j] = (*result)[i][k] + (*result)[k][j];
}

void show_result(Graph* g, int** result) {
    if (!g || !result) {
        printf("Нет данных для отображения!\n");
        return;
    }

    printf("\n=== Результаты алгоритма Флойда ===\n");
    printf("Матрица кратчайших путей:\n");
    printf("(0 означает отсутствие пути)\n\n");

    int limit = g->v > 15 ? 15 : g->v;

    printf("    ");
    for (int j = 0; j < limit; j++) printf("  %2d", j);
    if (limit < g->v) printf(" ...");
    printf("\n");

    for (int i = 0; i < limit; i++) {
        printf("%2d: ", i);
        for (int j = 0; j < limit; j++)
            printf(result[i][j] == INF ? "   0" : "  %2d", result[i][j]);
        if (limit < g->v) printf(" ...");
        printf("\n");
    }

    printf("\nПримеры кратчайших путей:\n");
    int shown = 0;
    for (int i = 0; i < g->v && shown < 8; i++) {
        for (int j = 0; j < g->v && shown < 8; j++) {
            if (i != j) {
                if (result[i][j] == INF)
                    printf(" из %d в %d: нет пути\n", i, j);
                else
                    printf(" из %d в %d: %d\n", i, j, result[i][j]);
                shown++;
            }
        }
    }
}

void save_result(Graph* g, int** result, const char* name) {
    if (!g || !result) {
        printf("Нет данных для сохранения!\n");
        return;
    }

    char fname[MAX];
    sprintf(fname, "%s_result.txt", name);
    FILE* file = fopen(fname, "w");
    if (!file) {
        printf("Ошибка создания файла!\n");
        return;
    }

    fprintf(file, "=== РЕЗУЛЬТАТЫ АЛГОРИТМА ФЛОЙДА ===\n\n");

    fprintf(file, "Исходный граф (%d вершин):\n", g->v);
    fprintf(file, "   ");
    for (int j = 0; j < g->v; j++)
        fprintf(file, " %2d", j);
    fprintf(file, "\n");

    for (int i = 0; i < g->v; i++) {
        fprintf(file, "%2d: ", i);
        for (int j = 0; j < g->v; j++)
            fprintf(file, g->m[i][j] == INF ? "  0" : " %2d", g->m[i][j]);
        fprintf(file, "\n");
    }

    fprintf(file, "\nМатрица кратчайших путей:\n");
    fprintf(file, "   ");
    for (int j = 0; j < g->v; j++)
        fprintf(file, " %2d", j);
    fprintf(file, "\n");

    for (int i = 0; i < g->v; i++) {
        fprintf(file, "%2d: ", i);
        for (int j = 0; j < g->v; j++)
            fprintf(file, result[i][j] == INF ? "  0" : " %2d", result[i][j]);
        fprintf(file, "\n");
    }

    fprintf(file, "\nКратчайшие расстояния:\n");
    for (int i = 0; i < g->v; i++) {
        for (int j = 0; j < g->v; j++) {
            if (i != j) {
                if (result[i][j] == INF)
                    fprintf(file, "%d -> %d: нет пути\n", i, j);
                else
                    fprintf(file, "%d -> %d: %d\n", i, j, result[i][j]);
            }
        }
    }

    fclose(file);
    printf("Результаты сохранены в файл: %s\n", fname);
}

int get_int(int min, int max) {
    int value;
    char buffer[100];
    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) && sscanf(buffer, "%d", &value) == 1)
            if (value >= min && value <= max) return value;
        printf("Введите число от %d до %d: ", min, max);
    }
}

int main() {
    setlocale(LC_ALL, "RUS");

    print_title_page();

    printf("Нажмите Enter для продолжения...");
    getchar();

    clear_screen();

    printf("\n");
    printf("=============================================\n");
    printf("   РЕАЛИЗАЦИЯ АЛГОРИТМА ФЛОЙДА\n");
    printf("   для поиска кратчайших путей в графе\n");
    printf("=============================================\n");
    printf("\n");

    Graph* graph = NULL;
    int** result = NULL;
    int params_set = 0, vertices = 0, weighted = 0, directed = 0, max_weight = 1;

    while (1) {
        printf("\n========== МЕНЮ ==========\n");
        printf("1. Задать параметры графа\n");
        printf("2. Сгенерировать случайный граф\n");
        printf("3. Показать текущий граф\n");
        printf("4. Выполнить алгоритм Флойда\n");
        printf("5. Загрузить граф из файла\n");
        printf("6. Сохранить результаты в файл\n");
        printf("0. Выход\n");
        printf("==========================\n");
        printf("Выбор: ");

        int choice = get_int(0, 6);

        switch (choice) {
        case 0:
            if (graph) free_graph(graph);
            if (result) {
                for (int i = 0; i < (graph ? graph->v : 0); i++)
                    free(result[i]);
                free(result);
            }
            printf("\nВыход...\n");
            return 0;

        case 1:
            printf("\nКоличество вершин (2-100): ");
            vertices = get_int(2, 100);

            printf("Тип графа (1-взвешенный, 2-невзвешенный): ");
            weighted = get_int(1, 2) == 1;

            if (weighted) {
                printf("Максимальный вес ребра (1-100): ");
                max_weight = get_int(1, 100);
            }

            printf("Ориентация (1-ориентированный, 2-неориентированный): ");
            directed = get_int(1, 2) == 1;

            params_set = 1;
            printf("Параметры установлены!\n");
            break;

        case 2:
            if (!params_set) {
                printf("Сначала задайте параметры!\n");
                break;
            }

            if (graph) free_graph(graph);
            graph = create_graph(vertices, weighted, directed, max_weight);

            if (graph) {
                generate_graph(graph);
                printf("\nГраф сгенерирован!\n");
                show_graph(graph, 0);
                save_graph(graph, "graph");
            }
            break;

        case 3:
            if (graph) show_graph(graph, 0);
            else printf("Граф не создан!\n");
            break;

        case 4:
            if (!graph) {
                printf("Сначала создайте граф!\n");
                break;
            }

            if (result) {
                for (int i = 0; i < graph->v; i++) free(result[i]);
                free(result);
                result = NULL;
            }

            printf("\nВыполняем алгоритм Флойда...\n");
            floyd_algorithm(graph, &result);

            printf("Готово!\n");
            show_result(graph, result);
            break;

        case 5: {
            printf("\nИмя файла (без .txt): ");
            char filename[MAX];
            scanf("%s", filename);
            while (getchar() != '\n');

            Graph* loaded = load_from_file(filename);
            if (loaded) {
                if (graph) free_graph(graph);
                graph = loaded;
                params_set = 1;

                if (result) {
                    for (int i = 0; i < graph->v; i++) free(result[i]);
                    free(result);
                    result = NULL;
                }
            }
            break;
        }

        case 6:
            if (!graph || !result) {
                printf("Сначала выполните алгоритм Флойда!\n");
                break;
            }

            printf("\nИмя для файла: ");
            char result_name[MAX];
            scanf("%s", result_name);
            while (getchar() != '\n');

            save_result(graph, result, result_name);
            break;

        default:
            printf("Неверный выбор!\n");
        }
    }

    return 0;
}