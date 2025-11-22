#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
#include <iomanip>
//#include sqll.h  // for traversals

using namespace std;

struct edge
{
    struct vertex* dest;
    edge* eNext;
    int weight;
};

struct vertex
{
    char data;
    vertex* vNext;
    edge* aHead;//adj list head
};

//Queue Stuff
class Queue
{
    private:
        int capacity;
        int front;
        int rear;
        int queueSize;
        int* arr;

    public:
        Queue(int cap);
        ~Queue();

        void enqueue(int value);
        int dequeue();
        bool isEmpty();
        int peek();
};

//stack stuff
class Stack{
private:

    int capacity;
    int* arr;
    int top;

public:
    Stack(int cap);
    ~Stack();

void push(int value);
int pop();
int peek();
bool isEmpty();
};

//graph
class Graph
{
    private:
        vertex* vertices; // list of vertices
        int** adjMatrix;
        bool* visited;
        int maxVertices;
        int numVertices;

    public:
        Graph(int maxV);
        ~Graph();

        //core operations
        void addVertex(char data);
        void addEdge(char src, char dest, int weight);
        void removeVertex(char data);
        void removeEdge(char src, char dest); // src is source vertex: starting vertex of an edge when your adding it to the graph. Dest is the destination vertex. 

        // traversal algorithms
        void bfsL(char start);
        void bfsM(char start);
        void dfsL(char start);
        void dfsM(char start);
        
        // display
        void displayList();
        void displayMatrix();

        //optional
        bool detectCycle(char start);

};




#endif