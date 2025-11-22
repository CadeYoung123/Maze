#include "graph.h"

Graph::Graph(int maxV)
{
    maxVertices = maxV;
    numVertices = 0;
    vertices = nullptr;

    visited = new bool[maxVertices] {false};

    adjMatrix = new int*[maxVertices]; // a pointer of rows
    // each int* stores a row
    for(int i = 0; i < maxVertices; i++){
        adjMatrix[i] = new int[maxVertices];
        for (int j = 0; j < maxVertices; j++)
            adjMatrix[i][j] = 0;
    }
}

Graph::~Graph()
{
    delete[] visited;

    for(int i = 0; i < maxVertices; i++)
        delete[] adjMatrix[i];

    delete[] adjMatrix;

    vertex* tempVertex;
    while(vertices)
    {
        edge* tempEdge;
        // free the memory of the neighbor list of that vertex
        while(vertices->aHead)
        {
            tempEdge = vertices->aHead;
            vertices->aHead = vertices->aHead->eNext;
            delete tempEdge;
        }
        // free that vertex itself
        tempVertex = vertices;
        vertices = vertices->vNext;
        delete tempVertex;
    }
}

void Graph::addVertex(char data)
{
    if(numVertices >= maxVertices)
    {
        cout << "Max number of vertices reached. Can't add!" << endl;
        return;
    }

    vertex* newVertex = new vertex;
    newVertex->data = data;
    newVertex->vNext = vertices; // add at the beg of the vertices list
    vertices = newVertex; // make it the new head of the vertex list
    newVertex->aHead = nullptr;

    numVertices++;
}

void Graph::addEdge(char src, char dest, int weight)
{
    vertex* srcVertex = vertices; // start searching for source vertex at head
    vertex* destVertex = vertices; // start searching for destinaton vertex at head

    // find src and dest vertices
    while(srcVertex && srcVertex->data != src)
    {
        srcVertex = srcVertex->vNext; //traverse list for source
    }
    while(destVertex && destVertex->data != dest)
    {
        destVertex = destVertex->vNext; //traverse list for destination
    }

    if(!srcVertex || !destVertex)
    {
        cout << "Vertices not found - can't add an edge" << endl;
        return;
    }

    // Adj list - undirected graph
    edge* newEdge = new edge;
    newEdge->dest = destVertex;
    newEdge->weight = weight;
    newEdge->eNext = srcVertex->aHead;//link the edge to the front of the adj list
    srcVertex->aHead = newEdge;//make the new edge the new head of src vertex's adj list

    // Since undirected, add the reverse edge as well
    newEdge = new edge;
    newEdge->dest = srcVertex;
    newEdge->weight = weight;
    newEdge->eNext = destVertex->aHead;
    destVertex->aHead = newEdge;

    // Adj Matrix
    int srcIndex = srcVertex->data - 'A';
    int destIndex = destVertex->data - 'A';
    adjMatrix[srcIndex][destIndex] = weight;
    adjMatrix[destIndex][srcIndex] = weight;
}

void Graph::removeVertex(char data)
{
    // find the vertex
    vertex* temp = vertices;
    vertex* prev = nullptr;

    while(temp && temp->data != data)
    {
        prev = temp;
        temp = temp->vNext;
    }
    
    if(!temp)
    {
        cout << "Vertex not found - can't remove" << endl;
        return;
    }

    // remove that vertex from the adj list of all other vertices
    for(vertex* v = vertices; v != nullptr; v = v->vNext)
    {
        edge* e = v->aHead;
        edge* prevEdge = nullptr;
        while(e)
        {
            if(e->dest->data == data)
            {
                if(prevEdge)
                    prevEdge->eNext = e->eNext;
                else
                    v->aHead = e->eNext;
                delete e;
                break;
            }
            prevEdge = e;
            e = e->eNext;
        }
    }

    // remove the vertex
    if(prev)
        prev->vNext = temp->vNext;
    else
        vertices = temp->vNext;

    delete temp;

    // Adj matrix
    int index = temp->data - 'A';
    for(int i = 0; i < maxVertices; i++)
    {
        adjMatrix[i][index] = 0;
        adjMatrix[index][i] = 0;
    }

    numVertices--;
}

void Graph::removeEdge(char src, char dest)
{
    vertex* srcVertex = vertices;
    vertex* destVertex = vertices;

    edge* srcToDest = NULL;
    edge* destToSrc = NULL;

    // find src and dest vertices
    while(srcVertex && srcVertex->data != src)
    {
        srcVertex = srcVertex->vNext;

    }
    while(destVertex && destVertex->data != dest)
    {
        destVertex = destVertex->vNext;
    }

    if(!srcVertex || !destVertex)
    {
        cout << "Vertices not found - can't remove an edge from a vertex that does not exist." << endl;
        return;
    }

    //Adj. List - Undirected Graph
    edge* currentEdge = srcVertex->aHead;
    edge* previousEdge = NULL;

    while(currentEdge != NULL){//traversal
        if (currentEdge->dest == destVertex){//correct edge found
            if(previousEdge == NULL){//means that currentEdge is the current head of the list
                srcVertex->aHead = currentEdge->eNext; //have to move the head node up for the future
            } else {
                previousEdge->eNext = currentEdge->eNext;//if the node isnt the head
            }
            delete currentEdge;
            break;
        }

        previousEdge = currentEdge;//update and rerun the loop
        currentEdge = currentEdge->eNext;
    }
    
     //Adj. List - Remove Opposite Edge as well b/c undirected

    currentEdge = destVertex->aHead;
    previousEdge = NULL;

 while(currentEdge != NULL){//traversal
        if (currentEdge->dest == srcVertex){//correct edge found
            if(previousEdge == NULL){//means that currentEdge is the current head of the list
                destVertex->aHead = currentEdge->eNext; //have to move the head node up for the future
            } else {
                previousEdge->eNext = currentEdge->eNext;//if the node isnt the head, unlink the node
            }
            delete currentEdge;
            break;
        }

        previousEdge = currentEdge;//update and rerun the loop
        currentEdge = currentEdge->eNext;
    }

    //Adj. Matrix

    int srcIndex = srcVertex->data - 'A';
    int destIndex = destVertex->data - 'A';
    adjMatrix[srcIndex][destIndex] = 0;
    adjMatrix[destIndex][srcIndex] = 0;
}

void Graph::displayList()
{
    for(vertex* v = vertices; v != nullptr; v = v->vNext)
    {
        cout << v->data << " -> ";
        for(edge* e = v->aHead; e != nullptr; e = e->eNext)
        {
            cout << e->dest->data << " (" << e->weight << ") -> ";
        }
        cout << "null" << endl;
    }
    cout << endl;
}

void Graph::displayMatrix()
{
    cout << "     ";
    for(int i = 0; i < maxVertices; i++)
    {
        cout << setw(3) << char('A' + i) << " "; // column headers
    }
    cout << endl;
    cout << "   ";
    
    for(int i = 0; i < maxVertices; i++)
    {
        cout << "-----";
    }
    cout << endl;

    for(int i = 0; i < maxVertices; i++)
    {
        cout << setw(3) << char('A' + i) << " |"; // row header
        for(int j = 0; j < maxVertices; j++)
        {
            cout << setw(3) << adjMatrix[i][j] << " ";
        }
        cout << endl;
    }
}

void Graph::bfsL(char start){//bfs adj list
      // start searching for source vertex at head
     vertex* srcVertex = vertices;
    // find src
   while(srcVertex && srcVertex->data != start)
    {
        srcVertex = srcVertex->vNext; //traverse list for source
    }

    //needs to be used more than once, reset all visited booleans to false
    vertex* currentNode = vertices;
    
    for(int i = 0; i < maxVertices; i++)
    {
        visited[i] = false;
    }

        Queue q(maxVertices);//create the new queue.

    int firstIndex = srcVertex->data - 'A';//conversion
    visited[firstIndex] = true;
    q.enqueue(firstIndex);

        while(q.isEmpty() == false)
        {//bfs traversal
            int currentIndex = q.peek();

            q.dequeue();

            char currentData = 'A' + currentIndex;

            vertex* currentVertex = vertices;
                while(currentVertex != NULL && currentVertex->data != currentData){
                    currentVertex = currentVertex->vNext;//traverse
                }
  
                cout << currentData << " ";

                for(edge* e = currentVertex-> aHead; e != NULL; e = e->eNext){//traverse through the adj list
                    int neighborIndex = e->dest->data - 'A';

                    if(visited[neighborIndex] == false){
                        visited[neighborIndex] = true;//updata list
                        q.enqueue(neighborIndex);//set up the next node
                    }
                }
        }
    }

void Graph::bfsM(char start){//logic basically the same as bfsL
    
    int firstIndex = start - 'A';

    for(int i = 0; i < maxVertices; i++)//reset
    {
        visited[i] = false;
    }

    
    Queue q(maxVertices);//create the new queue.


    visited[firstIndex] = true;
    q.enqueue(firstIndex);//manually enter first index - makes sure function has something

        while(q.isEmpty() == false)
        {//bfs traversal
            int currentIndex = q.peek();//copy

            q.dequeue();

            char currentData = 'A' + currentIndex;

            vertex* currentVertex = vertices;
                while(currentVertex != NULL && currentVertex->data != currentData){
                    currentVertex = currentVertex->vNext;//traverse
                }
  
                cout << currentData << " ";

                for(int i = 0; i < maxVertices; i++){//traverse through the adj list

                    if(visited[i] == false && adjMatrix[currentIndex][i] != 0){//check if connectin exists and hasnt been visited
                        visited[i] = true;//updata list
                        q.enqueue(i);//set up the next node
                    }
                }
        }
    }

void Graph::dfsL(char start){
    int firstIndex = start - 'A';

    for(int i = 0; i < maxVertices; i++)
    {
        visited[i] = false;
    }//update
    
    Stack s(maxVertices);//stack w/ size max vert.
    s.push(firstIndex);


    while(s.isEmpty() != true){
        int currentIndex = s.pop();

    if(visited[currentIndex] == false){
        visited[currentIndex] = true;
        char currentData = 'A' + currentIndex;
        cout << currentData << " ";

        vertex* currentVertex = vertices;//find the current
        while(currentVertex != NULL && currentVertex->data != currentData){
            currentVertex = currentVertex->vNext;//traverse
        }
    
        if(currentVertex != NULL){ 

         for(edge* e = currentVertex-> aHead; e != NULL; e = e->eNext){//traverse through the adj list
                    int neighborIndex = e->dest->data - 'A';

            if(visited[neighborIndex] == false){
                s.push(neighborIndex);
            }
        }
}
}
}
}

void Graph::dfsM(char start){
    int firstIndex = start - 'A';

    for(int i = 0; i < maxVertices; i++)
    {
        visited[i] = false;
    }//update


     Stack s(maxVertices);//stack w/ size max vert.
    s.push(firstIndex);


    while(s.isEmpty() != false){
        int currentIndex = s.pop();

    if(visited[currentIndex] == false){
        visited[currentIndex] = true;
        char currentData = 'A' + currentIndex;
        cout << currentData << " ";
    

         for(int i = 0; i < maxVertices; i++){//traverse through the matrixZZ
            if(visited[i] == false && adjMatrix[currentIndex][i] != 0){
                s.push(i);
            }
        }
}
}
} 

bool Graph::detectCycle(char start){
    int* yOrNParent = new int[maxVertices];//makes it easier to track parents
    for(int i = 0; i < maxVertices; i++)
    {
        visited[i] = false;
        yOrNParent[i] = -1;//by default, no nodes have parents
    }//update

    int firstIndex = start - 'A';
    Queue q(maxVertices);

    visited[firstIndex] = true;
    q.enqueue(firstIndex);

    while(q.isEmpty() ==  false){//go through all vertices
        int currentIndex = q.dequeue();

         vertex* currentVertex = vertices;
         char currentData = 'A' + currentIndex;
                while(currentVertex != NULL && currentVertex->data != currentData){
                    currentVertex = currentVertex->vNext;//traverse
                }

    if(currentVertex != NULL){//make sure vert exists
        for(edge* e = currentVertex-> aHead; e != NULL; e = e->eNext){//traverse through the adj list
                    int neighborIndex = e->dest->data - 'A';

                    if(visited[neighborIndex] == false){
                        visited[neighborIndex] = true;//updata list
                        q.enqueue(neighborIndex);//set up the next node
                    }
                    if(neighborIndex != yOrNParent[currentIndex]){
                        delete[] yOrNParent;//delete problematic index
                        cout<<"Cycle Detected!\n";
                        return true;
                    }
        }
    }
}//end of while
delete[]yOrNParent;//delete the temporary array
cout<<"No Cycle Detected\n";
return false; //if none of the if statements triggered, there is not loop
}

//Queue Stuff//

Queue::Queue(int cap){
    capacity = cap;
    arr = new int[capacity];
    front = -1;
    rear = -1;
    queueSize = 0;
}

Queue::~Queue(){
    delete[] arr;
}

void Queue::enqueue(int value) {
    if (rear >= capacity - 1){
        cout << "Queue overflow" << endl;
        return;
    }
    if(isEmpty()){
        front = 0;
        rear = 0;
    }
    else{
        rear++;
    }
    arr[rear] = value;
    queueSize++;
}

int Queue::dequeue() {
    if(isEmpty()){
        cout << "Queue underflow" << endl;
        return -1;
    }
    int dequeued = arr[front];
    front++;
    queueSize--;

    if(isEmpty()){
        front = -1;
        rear = -1;
    }

    return dequeued;
}

bool Queue::isEmpty(){
    return queueSize == 0;
}

int Queue::peek(){
    return arr[front];
}

//stack stuff
Stack::Stack(int cap){
    capacity = cap;
    arr = new int[capacity];
    top = -1;
}

Stack::~Stack()
{
    delete[] arr;
}

void Stack::push(int value) {
    if (top >= capacity){
        cout << "Stack overflow" << endl;
        return;
    }
    top++;
    arr[top] = value;

}

int Stack::pop() {
    if (isEmpty()){
        cout << "Stack underflow" << endl;
        return -1;
    }
    int popped = arr[top--];
    return popped;

}

int Stack::peek() {
    if(isEmpty()){
        cout << " Stack is empty" << endl;
        return -1;
    }

    return arr[top];
}


bool Stack::isEmpty() {
    return top == -1;

}


