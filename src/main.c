#include <stdio.h>
#include <math.h>
#include <gtk/gtk.h>
#include "const.h"
#include "queue.h"  
#include "table.h" 
#include "vertex.h"
#include "draw.h"
#include "prim.h"
#include "connect.h"

// Обработка с saturation выполнена с ограниченями для задачи поиска остовного дерева

// Добавление со всплытием
void bubble_add(int *arr, int a) {
    int i = MAX_MULTIPLICITY - 2; // Начинаем с предпоследнего элемента
    
    // Цикл идет, пока мы внутри массива, элемент больше 'a' И элемент не равен 0 
    // (нули в конце мы просто перешагиваем, пока не дойдем до реальных данных)
    while (i >= 0 && (arr[i] > a || arr[i] == 0)) {
        // Если это просто пустой нуль в самом конце, мы его не сдвигаем,
        // а просто ищем, где начинаются настоящие данные
        if (arr[i] != 0 || (i < MAX_MULTIPLICITY - 1 && arr[i + 1] != 0)) {
            arr[i + 1] = arr[i];
        }
        i--;
    }

    // 3. Вставляем элемент на найденное место
    arr[i + 1] = a;
}

// Инициализация графа
// Чтение инциндентности в модифицированный формат
void init_graph(table_t *t, table_t *weights) {

    // Открытие файла
    FILE *file;
    file = fopen("graph.txt", "r");

    // Чтение кол-во вершин
    int n, r;
    fscanf(file, "%d %d", &n, &r);
    

    // Выделение памяти под таблицы (r c запасом)
    t->rows = n;
    t->cols = 0;
    t->table = malloc(t->rows * sizeof(int*));
    for(int i=0; i<t->rows; i++)
        t->table[i] = calloc(r, sizeof(int));

    weights->cols = MAX_MULTIPLICITY;
    weights->table = malloc(r * sizeof(int*));
    for(int i=0; i<r; i++) {
        weights->table[i] = calloc(weights->cols, sizeof(int)); 
    }

    // Создаем временную матрицу
    int **temp_file_matrix = malloc(n * sizeof(int*));
    for(int i = 0; i < n; i++) {
        temp_file_matrix[i] = malloc(r * sizeof(int));
        for(int j = 0; j < r; j++) {
           fscanf(file, "%d", &temp_file_matrix[i][j]); 
        }
    }

    int c;
    for(int j=0; j<r; j++){
        int a = -1;
        int b = -1;
        int w = 0;
        for(int i=0; i<n; i++){
            c = temp_file_matrix[i][j];
            if(c){
                if(a == -1){
                    a = i;
                    b = i; // Новое значение - петля
                    w = c;
                } else b = i;
            }
        }
        int flag = 1; // новое значение
        for(int e=0; e<t->cols; e++) {

            // Проверка, данное ребро петля
            int connections = 0;
            for(int i=0; i<n; i++) {
                if(t->table[i][e]) connections++;
                if(connections == 2) break;
            }

            if((connections == 1 && a==b || connections == 2 && a!=b) && t->table[a][e] && t->table[b][e]) {
                bubble_add(weights->table[e], w);
                t->table[a][e]++;
                if(a!=b) t->table[b][e]++;
                flag = 0;
                break;
            }
        }
        if(flag){
            bubble_add(weights->table[t->cols], w);
            t->table[a][t->cols]++;
            if(a!=b) t->table[b][t->cols]++;
            t->cols++;
        }
    }

    weights->rows = t->cols;

    // Освобождаем временную матрицу
    for(int i = 0; i < n; i++) free(temp_file_matrix[i]);
    free(temp_file_matrix);

    // Вывод инцидентности
    printf("\nZDELAL\n");
    for (int i=0; i < t->rows; i++){
        for (int j=0; j < t->cols; j++)
            printf("%d ", t->table[i][j]);
        printf("\n");
    }printf("\n");

    printf("\n");
    for (int i=0; i < weights->rows; i++){
        for (int j=0; j < weights->cols; j++)
            printf("%d ", weights->table[i][j]);
        printf("\n");
    }printf("\n");
}

// Вычисление насыщенности (матрица смежности)
gdouble func_saturation(table_t **graphs_array, int edge) {
    gdouble saturation = SATURATION;
    // Корневой граф
    table_t *graph = graphs_array[0];
    // Дерево для saturation
    table_t *tree = graphs_array[2];
    // Вершины
    int a = -1, b = -1;
    //int w = 0;
    for(int i=0; i<graph->rows; i++) {
        if(graph->table[i][edge]) {
            if (a == -1){
                a = i;
                //w = graphs_array[1]->table[edge][0];
            } else b = i;
        }
    }
    //if(a > -1 && b > -1 &&) Верно для начальных условий
    if(a < tree->rows && b < tree->cols && tree->table[a][b]) saturation = 1;
    return saturation;
}

// Отрисовка графа в ШИРИНУ
vertex_t *draw_BFS(cairo_t *cr, table_t **graphs_array) {

    // Корневой граф
    table_t *graph = graphs_array[0];
    table_t *weights = graphs_array[1];

    vertex_t *rendered_vertex = calloc(graph->rows, sizeof(vertex_t)); // Позиция   индекс = имя вершины
    int *rendered_edge = calloc(graph->cols, sizeof(int)); // Старт-конец     индекс = имя ребра
    ring_buffer_t *queue = create_queue(graph->rows);

    // Помещаем корень в очередь
    int is_center = 1;

    // Добавить в очередь
    push(queue, graph->start, CENTR_X, CENTR_Y, 0);  
    // Поставили на рендер
    rendered_vertex[graph->start].init = 1;
    //rendered_vertex[start].name = start;
    rendered_vertex[graph->start].x = CENTR_X;
    rendered_vertex[graph->start].y = CENTR_Y;
    //rendered_vertex[start].parent_angle = 0;                     

    while (queue -> head != queue -> tail) {
        // Петля
        int loop = 0, flag = -1;

        // Извлекаем текущую вершину
        vertex_t vertex;
        pop(queue, &vertex);

        // Отрисовка текущей вершины
        draw_vertex(cr, vertex.x, vertex.y, vertex.name, 1);
        //rendered_vertex[vertex.name] = 1;

        // Cчитаем всех соседей текущей вершины vertex
        int *edges = calloc(graph->cols, sizeof(int));; // Массив ребер исходящих из вершины
        int k = 0; // Кол-во исходящих ребер
        for (int e = 0; e < graph->cols; e++) {
            if (graph->table[vertex.name][e]) {
                int v = connected_vertex(graph, e, vertex.name);
                if (v == -1){
                    loop = 1; flag = e;
                } else if (rendered_vertex[v].init){                   
                    if(!rendered_edge[e]){
                        // Рисуем цикличное ребро
                        draw_cycle(cr, vertex, rendered_vertex[v], weights->table[e], graph->table[vertex.name][e], func_saturation(graphs_array, e));
                        rendered_edge[e] = 1;
                    }
                } else edges[k++] = e;

            }
        }

        k += 2 * loop; // Дополнительные ребра для петли

        // Угол между ребрами (в радианах)
        gdouble angle_step = G_PI;
        if (is_center)
            angle_step *= 2.0 / k;
        else
            angle_step /= k + 1;

        // Перебор всех дочерних ребер 
        for (int i = 0; i < k; i++) {
            // Отрисуем ребро

            // Угол текущего ребра
            gdouble angle = (i + (is_center==0)) * angle_step + vertex.parent_angle - G_PI/2;

            if (loop && flag != -1) {

                // Угол для конечной точки
                gdouble angle2 = (++i + (is_center==0)) * angle_step + vertex.parent_angle - G_PI/2;
                if (angle2 - angle > G_PI/2) angle2 = angle + G_PI/2;

                // Рисуем петлю
                rendered_edge[edges[i - 2*loop]] = 1;

                draw_loop(cr, vertex.x, vertex.y, angle, angle2, weights->table[flag][0], SATURATION);
                for (int count = 1; count < graph->table[vertex.name][flag]; count++) 
                    draw_loop(cr, vertex.x, vertex.y, angle + count * PI_DEVIATION, angle2 - count * PI_DEVIATION, weights->table[flag][count], SATURATION);
                
                // Петли больше нет
                flag = -1;
                continue;
            }

            // Начальная точка (на окружности круга)
            gdouble x1 = vertex.x + VERTEX_RADIUS * cos(angle);
            gdouble y1 = vertex.y + VERTEX_RADIUS * sin(angle); 

            // Конечная точка (на расстоянии l от окружности)
            gdouble x2 = vertex.x + (VERTEX_RADIUS + EDGE_LENGTH) * cos(angle);
            gdouble y2 = vertex.y + (VERTEX_RADIUS + EDGE_LENGTH) * sin(angle);

            // Рисуем ребро
            draw_edge(cr, x1, y1, x2, y2, weights->table[edges[i - 2*loop]], graph->table[vertex.name][edges[i - 2*loop]], func_saturation(graphs_array, edges[i - 2*loop]));
            rendered_edge[edges[i - 2*loop]] = edges[i - 2*loop];                      
            
            // Координаты следущей вершины
            gdouble new_x = x2 + VERTEX_RADIUS * cos(angle);
            gdouble new_y = y2 + VERTEX_RADIUS * sin(angle);

            // Данные для следующей дочерней вершины //queue[tail++] = v
            int v = connected_vertex(graph, edges[i-2*loop], vertex.name);

            // Добавить в очередь
            push(queue, v, new_x, new_y, angle);

            // Поставили на рендер
            rendered_vertex[v].init = 1;
            //rendered_vertex[v].name = v;
            rendered_vertex[v].x = new_x;
            rendered_vertex[v].y = new_y;
            //rendered_vertex[v].parent_angle = angle;
        }

        // Центр прошли
        is_center = 0;
    }

    // Освобождение памяти
    free_queue(queue);
    free(rendered_edge);
    rendered_edge = NULL;

    // Пройденные вершины
    return rendered_vertex;

}
/*
   Размер: n
   Проверка связности
   graph - линейный массив вершин 
*/
int connected_graph(vertex_t *graph, int n) {
    for (int i = 0; i < n; i++) {
        if(!graph[i].init)
            return 0;
    }
    return 1;
}

// Функция отрисовки
static gboolean draw_callback(GtkWidget *widget, cairo_t *cr, gpointer data) {
    
    // Получаем размеры области рисования
    gint width = gtk_widget_get_allocated_width(widget);
    gint height = gtk_widget_get_allocated_height(widget);
    
    // Очищаем область рисования
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_paint(cr);

    // Обход графов                    Массив указателей на графы
    vertex_t *was_drawn = draw_BFS(cr, (table_t **) data);
    
    return FALSE;
}

// Оптимальный старт отрисовки
int opt_start(table_t *graph) {

    int max = 0, max_sum = 0;
    int sum_edge=0;
    for (int i=0; i<graph->rows; i++){
        for (int e=0; e<graph->cols; e++){
            if(graph->table[i][e])
                sum_edge++;
        }if (sum_edge > max_sum){
            max_sum = sum_edge;
            max = i;
        }
        sum_edge=0;
    }
    return max;
}

int main(int argc, char **argv) {
    
    // Массив указателей на графы
    table_t **graphs_array = g_malloc(sizeof(table_t*) * DEPTH);

    // Выделение памяти для каждого  графа
    for (int g = 0; g < DEPTH; g++) {
        graphs_array[g] = g_new(table_t, 1);
    }
    
    // Инициализация корневого графа
    init_graph(graphs_array[0], graphs_array[1]);
    //           корневой          веса         
    // Создание дерева
    int res = tree_prim(graphs_array);
    if(res) printf("\nNO MST\n");
    //           корневой          результат
    
    printf("\n");
    for (int i=0; i < graphs_array[0]->rows; i++){
        for (int j=0; j < graphs_array[0]->cols; j++)
            printf("%d ", graphs_array[0]->table[i][j]);
        printf("\n");
    }printf("\n");

    // Оптимальный центр графа
    graphs_array[0]->start = opt_start(graphs_array[0]);

    // Инициализация GTK
    gtk_init(&argc, &argv);

    // Переменные
    GtkWidget *window;
    GtkWidget *drawing_area;
    
    // Создаем окно
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Визуализация графа");
    gtk_window_set_default_size(GTK_WINDOW(window), WINDOW_WIDTH, WINDOW_LENGTH);
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
    
    // Сигнал закрытия окна
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    
    // Создаем область рисования
    drawing_area = gtk_drawing_area_new();
    gtk_widget_set_size_request(drawing_area, WINDOW_WIDTH, WINDOW_LENGTH);
    
    // Подключаем сигнал отрисовки
    g_signal_connect(drawing_area, "draw", G_CALLBACK(draw_callback), graphs_array);
    
    // Добавляем область рисования в окно
    gtk_container_add(GTK_CONTAINER(window), drawing_area);
    
    // Показываем все виджеты
    gtk_widget_show_all(window);
    
    // Запускаем главный цикл GTK
    gtk_main();

    // Освобождение памяти
    for(int g = 0; g < DEPTH; g++){
        if(graphs_array[g]){
            for(int i=0; i<graphs_array[g]->rows; i++){
                free(graphs_array[g]->table[i]);
                graphs_array[g]->table[i] = NULL;
            }

            free(graphs_array[g]->table);
            graphs_array[g]->table = NULL;

            free(graphs_array[g]);
            graphs_array[g] = NULL;
        }
    }
    g_free(graphs_array);
    graphs_array = NULL;

    return 0;
}