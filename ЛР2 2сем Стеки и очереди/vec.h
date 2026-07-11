#ifndef VEC
#define VEC


typedef struct {
    char *id;
    int ta;
    int ts;
} VectorElement;

typedef struct Deque {
    VectorElement *data;
    int capacity;
    int size;
}Deque;

VectorElement* createElement(const char *id, const int ta, const int ts);

int num_of_pac(int *num);

#endif