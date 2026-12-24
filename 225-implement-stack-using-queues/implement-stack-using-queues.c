typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* front;
    Node* rear;
    int size;
} MyStack;

// Create Stack
MyStack* myStackCreate() {
    MyStack* obj = malloc(sizeof(MyStack));
    obj->front = NULL;
    obj->rear = NULL;
    obj->size = 0;
    return obj;
}

// Enqueue
void enqueue(MyStack* obj, int x) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = x;
    newNode->next = NULL;

    if (obj->rear == NULL) {
        obj->front = obj->rear = newNode;
    } else {
        obj->rear->next = newNode;
        obj->rear = newNode;
    }

    obj->size++;
}

// Dequeue
int dequeue(MyStack* obj) {
    Node* temp = obj->front;
    int x = temp->data;

    obj->front = obj->front->next;

    if (obj->front == NULL)
        obj->rear = NULL;

    free(temp);
    obj->size--;

    return x;
}

// Push
void myStackPush(MyStack* obj, int x) {
    int n = obj->size;

    enqueue(obj, x);

    for (int i = 0; i < n; i++) {
        int val = dequeue(obj);
        enqueue(obj, val);
    }
}

// Pop
int myStackPop(MyStack* obj) {
    return dequeue(obj);
}

// Top
int myStackTop(MyStack* obj) {
    return obj->front->data;
}

// Empty
bool myStackEmpty(MyStack* obj) {
    return obj->size == 0;
}

// Free
void myStackFree(MyStack* obj) {
    while (obj->front != NULL)
        dequeue(obj);

    free(obj);
}