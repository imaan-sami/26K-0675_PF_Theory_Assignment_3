#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Dot       { int type; float x, y; };
struct Line      { int type; float x1, y1, x2, y2; };
struct Triangle  { int type; float x1, y1, x2, y2, x3, y3; };
struct Square    { int type; float x, y, side; };
struct Rectangle { int type; float x, y, width, height; };


#define AREA 1
#define PERIMETER 2
#define DISTANCE 3

float dist(float x1, float y1, float x2, float y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

float calculateProperty(void *shapePtr, int propertyType) {
    int type = *(int *)shapePtr;   
    switch (type) {
    case 0: {
        struct Dot *d = (struct Dot *)shapePtr;
        if (propertyType == DISTANCE) return dist(0, 0, d->x, d->y);
        return 0;   
    }
    case 1: {
        struct Line *l = (struct Line *)shapePtr;
        if (propertyType == PERIMETER) return dist(l->x1, l->y1, l->x2, l->y2);
        if (propertyType == DISTANCE)  return dist(0, 0, (l->x1 + l->x2) / 2, (l->y1 + l->y2) / 2); // midpoint
        return 0;  
    }
    case 2: {
        struct Triangle *t = (struct Triangle *)shapePtr;
        if (propertyType == AREA) {
            float a = t->x1 * (t->y2 - t->y3) + t->x2 * (t->y3 - t->y1) + t->x3 * (t->y1 - t->y2);
            return fabs(a) / 2;
        }
        if (propertyType == PERIMETER)
            return dist(t->x1, t->y1, t->x2, t->y2) + dist(t->x2, t->y2, t->x3, t->y3) + dist(t->x3, t->y3, t->x1, t->y1);
        return dist(0, 0, (t->x1 + t->x2 + t->x3) / 3, (t->y1 + t->y2 + t->y3) / 3); // centroid
    }
    case 3: {
        struct Square *s = (struct Square *)shapePtr;
        if (propertyType == AREA) return s->side * s->side;
        if (propertyType == PERIMETER) return 4 * s->side;
        return dist(0, 0, s->x + s->side / 2, s->y + s->side / 2); // center
    }
    case 4: {
        struct Rectangle *r = (struct Rectangle *)shapePtr;
        if (propertyType == AREA) return r->width * r->height;
        if (propertyType == PERIMETER) return 2 * (r->width + r->height);
        return dist(0, 0, r->x + r->width / 2, r->y + r->height / 2); // center
    }
    }
    return 0;
}

int main() {
    void *shapes[5];
    const char *names[5] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};

    struct Dot *d = malloc(sizeof(struct Dot));
    *d = (struct Dot){0, 3, 4};

    struct Line *l = malloc(sizeof(struct Line));
    *l = (struct Line){1, 0, 0, 6, 8};

    struct Triangle *t = malloc(sizeof(struct Triangle));
    *t = (struct Triangle){2, 0, 0, 4, 0, 0, 3};

    struct Square *s = malloc(sizeof(struct Square));
    *s = (struct Square){3, 1, 1, 5};

    struct Rectangle *r = malloc(sizeof(struct Rectangle));
    *r = (struct Rectangle){4, 2, 2, 6, 4};

    shapes[0] = d; shapes[1] = l; shapes[2] = t; shapes[3] = s; shapes[4] = r;

    for (int i = 0; i < 5; i++) {
        int type = *(int *)shapes[i];
        printf("%s:\n", names[type]);
        printf("  Area: %.2f\n", calculateProperty(shapes[i], AREA));
        printf("  Perimeter/Length: %.2f\n", calculateProperty(shapes[i], PERIMETER));
        printf("  Distance from origin: %.2f\n", calculateProperty(shapes[i], DISTANCE));
    }

    for (int i = 0; i < 5; i++) free(shapes[i]);
    return 0;
}
