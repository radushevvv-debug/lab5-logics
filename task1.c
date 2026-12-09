#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int **allocate_matrix(int n)
{
    int **matrix = calloc((size_t)n, sizeof(*matrix));

    if (matrix == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < n; i++) {
        matrix[i] = calloc((size_t)n, sizeof(*matrix[i]));

        if (matrix[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(matrix[j]);
            }

            free(matrix);
            fprintf(stderr, "Memory allocation error\n");
            exit(EXIT_FAILURE);
        }
    }

    return matrix;
}

int read_probability(double *probability)
{
    char input[64];
    char *end;

    if (scanf("%63s", input) != 1) {
        return 0;
    }

    double value = strtod(input, &end);

    if (end == input || *end != '\0' || !(value >= 0.0 && value <= 100.0)) {
        return 0;
    }

    *probability = value;
    return 1;
}

void generate_graph(int **matrix, int n, double probability)
{
    for (int i = 0; i < n; i++) {
        matrix[i][i] = 0;

        for (int j = i + 1; j < n; j++) {
            double random_percent = 100.0 * rand() / ((double)RAND_MAX + 1.0);
            int edge = random_percent < probability;

            matrix[i][j] = edge;
            matrix[j][i] = edge;
        }
    }
}

int save_adjacency_matrix(int **matrix, int n)
{
    FILE *output = fopen("adjacency.txt", "w");

    if (output == NULL) {
        return 0;
    }

    fprintf(output, "%d\n", n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fprintf(output, "%d%c", matrix[i][j],
                    j == n - 1 ? '\n' : ' ');
        }
    }

    int failed = ferror(output);
    if (fclose(output) != 0) {
        return 0;
    }

    return !failed;
}

void print_matrix(int **matrix, int n)
{
    printf("\nAdjacency matrix:\n    ");

    for (int j = 0; j < n; j++) {
        printf("%3d", j + 1);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%3d ", i + 1);

        for (int j = 0; j < n; j++) {
            printf("%3d", matrix[i][j]);
        }

        printf("\n");
    }
}

size_t count_edges(int **matrix, int n)
{
    size_t count = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (matrix[i][j] == 1) {
                count++;
            }
        }
    }

    return count;
}

int vertex_degree(const int *row, int n)
{
    int degree = 0;

    for (int j = 0; j < n; j++) {
        degree += row[j];
    }

    return degree;
}

void print_vertices_by_degree(int **matrix, int n,
                              int degree, const char *title)
{
    int found = 0;

    printf("%s:", title);

    for (int i = 0; i < n; i++) {
        if (vertex_degree(matrix[i], n) == degree) {
            printf(" %d", i + 1);
            found = 1;
        }
    }

    if (!found) {
        printf(" none");
    }

    printf("\n");
}

void free_matrix(int **matrix, int n)
{
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }

    free(matrix);
}

int main(void)
{
    int n;
    double probability;

    printf("Enter the number of vertices: ");
    fflush(stdout);

    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "The number of vertices must be positive\n");
        return EXIT_FAILURE;
    }

    printf("Enter edge probability in percent (0-100): ");
    fflush(stdout);

    if (!read_probability(&probability)) {
        fprintf(stderr, "Edge probability must be between 0 and 100\n");
        return EXIT_FAILURE;
    }

    srand((unsigned int)time(NULL));

    int **matrix = allocate_matrix(n);
    generate_graph(matrix, n, probability);

    if (!save_adjacency_matrix(matrix, n)) {
        fprintf(stderr, "Could not save adjacency.txt\n");
        free_matrix(matrix, n);
        return EXIT_FAILURE;
    }

    print_matrix(matrix, n);

    printf("\nGraph size (number of edges): %zu\n",
           count_edges(matrix, n));

    printf("\nVertex degrees:\n");

    for (int i = 0; i < n; i++) {
        printf("Vertex %d: %d\n", i + 1,
               vertex_degree(matrix[i], n));
    }

    print_vertices_by_degree(matrix, n, 0, "Isolated vertices");
    print_vertices_by_degree(matrix, n, 1, "Pendant vertices");
    print_vertices_by_degree(matrix, n, n - 1, "Dominating vertices");

    printf("\nAdjacency matrix saved to adjacency.txt\n");

    free_matrix(matrix, n);
    return EXIT_SUCCESS;
}