#ifndef GRASP_H
#define GRASP_H

#define GRAPH_GRASP_VERSION "0.1.0"

typedef struct {
    const char *input_path;
    const char *output_path;
    double alpha;
    int max_iterations;
    unsigned int seed;
} GraspConfig;

void print_usage(const char *program_name);

#endif /* GRASP_H */
