#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int read_vertex_count(FILE *input)
{
    char line[64];
    char *end;

    if (fgets(line, sizeof(line), input) == NULL) {
        return 0;
    }

    errno = 0;
    long n = strtol(line, &end, 10);

    if (end == line || errno == ERANGE || n <= 0 || n > INT_MAX) {
        return 0;
    }

    while (isspace((unsigned char)*end)) {
        end++;
    }

    if (*end != '\0') {
        return 0;
    }

    return (int)n;
}

void free_matrix(int **matrix, int rows)
{
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
    }

    free(matrix);
}

int **allocate_matrix(int rows, size_t columns)
{
    int **matrix = calloc((size_t)rows, sizeof(*matrix));

    if (matrix != NULL) {
        for (int i = 0; i < rows; i++) {
            matrix[i] = columns == 0 ? NULL :
                calloc(columns, sizeof(*matrix[i]));

            if (columns != 0 && matrix[i] == NULL) {
                free_matrix(matrix, i);
                return NULL;
            }
        }
    }

    return matrix;
}

int read_adjacency_matrix(FILE *input, int **matrix, int n)
{
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            char cell;

            if (fscanf(input, " %c", &cell) != 1 ||
                (cell != '0' && cell != '1')) {
                return 0;
            }

            matrix[i][j] = cell - '0';

            if ((i == j && matrix[i][j] != 0) ||
                (i > j && matrix[i][j] != matrix[j][i])) {
                return 0;
            }
        }
    }

    return 1;
}

size_t count_edges(int **adjacency, int n)
{
    size_t count = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (adjacency[i][j] == 1) {
                count++;
            }
        }
    }

    return count;
}

void build_incidence_matrix(int **adjacency, int **incidence, int n)
{
    size_t column = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (adjacency[i][j] == 1) {
                incidence[i][column] = 1;
                incidence[j][column] = 1;
                column++;
            }
        }
    }
}

void print_incidence_matrix(int **matrix, int n, size_t columns)
{
    puts("\nIncidence matrix (rows: vertices, columns: edges):");

    if (columns == 0) {
        puts("The matrix has no columns because the graph has no edges.");
        return;
    }

    printf("     ");
    for (size_t j = 0; j < columns; j++) {
        printf("%4zu", j + 1);
    }
    putchar('\n');

    for (int i = 0; i < n; i++) {
        printf("%4d ", i + 1);

        for (size_t j = 0; j < columns; j++) {
            printf("%4d", matrix[i][j]);
        }

        putchar('\n');
    }
}

int vertex_degree(const int *row, size_t columns)
{
    int degree = 0;

    for (size_t j = 0; j < columns; j++) {
        degree += row[j];
    }

    return degree;
}

void print_vertices_by_degree(int **matrix, int n, size_t columns,
                              int expected_degree, const char *title)
{
    int found = 0;

    printf("%s:", title);

    for (int i = 0; i < n; i++) {
        if (vertex_degree(matrix[i], columns) == expected_degree) {
            printf(" %d", i + 1);
            found = 1;
        }
    }

    if (!found) {
        printf(" none");
    }

    putchar('\n');
}

void print_graph_properties(int **matrix, int n, size_t columns)
{
    printf("\nGraph size (number of edges): %zu\n", columns);
    puts("\nVertex degrees:");

    for (int i = 0; i < n; i++) {
        printf("Vertex %d: %d\n", i + 1, vertex_degree(matrix[i], columns));
    }

    print_vertices_by_degree(matrix, n, columns, 0, "Isolated vertices");
    print_vertices_by_degree(matrix, n, columns, 1, "Pendant vertices");
    print_vertices_by_degree(matrix, n, columns, n - 1, "Dominating vertices");
}

int main(void)
{
    FILE *input = fopen("adjacency.txt", "r");

    if (input == NULL) {
        fprintf(stderr, "Could not open adjacency.txt. Run task1 first.\n");
        return EXIT_FAILURE;
    }

    int n = read_vertex_count(input);

    if (n == 0) {
        fprintf(stderr, "Invalid vertex count in adjacency.txt.\n");
        fclose(input);
        return EXIT_FAILURE;
    }

    int **adjacency = allocate_matrix(n, (size_t)n);

    if (adjacency == NULL) {
        fprintf(stderr, "Memory allocation error.\n");
        fclose(input);
        return EXIT_FAILURE;
    }

    int valid_matrix = read_adjacency_matrix(input, adjacency, n);
    fclose(input);

    if (!valid_matrix) {
        fprintf(stderr, "Invalid adjacency matrix in adjacency.txt.\n");
        free_matrix(adjacency, n);
        return EXIT_FAILURE;
    }

    size_t columns = count_edges(adjacency, n);
    int **incidence = allocate_matrix(n, columns);

    if (incidence == NULL) {
        fprintf(stderr, "Memory allocation error.\n");
        free_matrix(adjacency, n);
        return EXIT_FAILURE;
    }

    build_incidence_matrix(adjacency, incidence, n);
    printf("Loaded graph from adjacency.txt (%d vertices).\n", n);
    print_incidence_matrix(incidence, n, columns);
    print_graph_properties(incidence, n, columns);

    free_matrix(incidence, n);
    free_matrix(adjacency, n);

    return EXIT_SUCCESS;
}