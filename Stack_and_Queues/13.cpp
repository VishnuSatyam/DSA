Understand the problem before the implementation
Imagine:
- Cache capacity = 3
- We insert keys: 1, 2, 3.
Our cache looks like this:
LRU Cache

Most recently used                                     Least recently used

3                          2                           1

Value: 30                 value 20                    value 10


Now suppose we access key 1.

What should happen?

Key 1 becomes the most recently used.


1                          3                           2

Value: 10                 value 30                    value 20


Now insert key 4.

Capacity is already full, so key 2 gets removed because it is the least recently used.

That's the fundamental logic.

concept used : 

1. Doubly Linked List (DLL)
You already know a Singly Linked List (SLL).

In an SLL, each node contains:
- Data
- Pointer to the next node.
In a DLL, each node contains:
- Data
- Pointer to the next node.
- Pointer to the previous node.

implementation of DLL:

class Node {
public:
    int key;
    int value;

    Node* prev;
    Node* next;

    Node(int k, int v) {
        key = k;
        value = v;
        prev = nullptr;
        next = nullptr;
    }
};


Notice something important: we store both key and value.

Why?

Because in LRU Cache, we need to identify which key should be removed from the HashMap when its corresponding node is evicted.

The  the biggest advantage of DLL for LRU Cache.

If we have the address of a node, we can:
- Remove it in O(1).
- Insert it at the beginning in O(1).
- Move it from one position to another in O(1).


How do we delete a node?
Suppose we want to delete node 20:

Before:
10 <-> 20 <-> 30


We simply connect its previous and next nodes:
node->prev->next = node->next;
node->next->prev = node->prev;


After:
10 <----------> 30


No traversal required!

Note: These two statements assume the node has both a previous and next node. We'll handle boundary cases using dummy nodes in LRU Cache.



Why is HashMap useful?
Imagine searching for key 30 in a normal array or linked list.

You may have to traverse every element.
- Array (unsorted): O(n)
- Linked List: O(n)
- HashMap: O(1) average time complexity.
HashMap uses a hash function to determine where a key should be stored.

Strictly speaking, HashMap operations are O(1) on average, not guaranteed O(1) in every situation.


Now connect both concepts to LRU Cache
This is where everything makes sense.

Imagine a cache with capacity 3.

We have:
Key:    1    2    3
Value: 10   20   30


We need two things:
1. Quickly find a key and its value.
2. Quickly determine which key was least recently used.
One data structure alone doesn't efficiently solve both requirements.


So we combine them.
LRU Cache Architecture


HashMap: 

Key → Address of corresponding DLL node
Key	Node address
1	Node A
2	Node B
3	Node C


Doubly Linked List

Maintains usage order (MRU → LRU)

1 : 10  <->       2 : 20       <->            3 : 30



The HashMap doesn't store the actual DLL node's data independently. It stores a pointer to that node.

For example:
unordered_map<int, Node*> mp;

It means:
- Key is an integer.
- Value is a pointer to a Node.
So:
mp[10] = addressOfNode10;

Now we can directly access that node without traversing the linked list.

And because it's a DLL, we can remove that node or move it to the front in O(1).

That's the entire reason we combine HashMap + DLL.





We need to implement three things:
Component	          Responsibility

Constructor	          Initialize cache capacity and data structures
get()	              Retrieve value and update usage order
put()	              Insert/update values and handle eviction

But we need some additional variables.
Step 2. What variables do we need?
Inside our class:

int cap;

unordered_map<int, Node*> mp;

Node* head;
Node* tail;


Let's understand each.

1. cap

Stores the maximum capacity of the cache.

2. mp

Stores the mapping:

Key → Address of corresponding DLL node


3. head and tail

These are pointers to dummy nodes at the beginning and end of our doubly linked list.
Step 3. Why do we need dummy head and tail nodes?
This is an important concept.

Instead of maintaining a linked list like:
10 <-> 20 <-> 30


We'll maintain:
HEAD <-> 10 <-> 20 <-> 30 <-> TAIL


Why?

Without dummy nodes, inserting or deleting the first or last element requires special conditions.

With dummy nodes, we can use the same pointer manipulation for every actual cache node.

Remember:
- head->next = Most recently used node.
- tail->prev = Least recently used node.


When the cache is empty:
HEAD <-> TAIL



Step 4. Understand the two helper operations
We'll need two helper functions.

A. Delete a node
void deleteNode(Node* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}


This disconnects a node from its current position.


B. Insert immediately after head
void insertAfterHead(Node* node) {
    Node* temp = head->next;

    node->next = temp;
    node->prev = head;

    head->next = node;
    temp->prev = node;
}


This makes the node the most recently used.

These two operations are the building blocks of get() and put().





Now let's start implementing the LRU Cache.

We'll build it step by step.

Step 1. Create the Node class
Each DLL node needs four things:
- key
- value
- prev
- next


class Node {
public:
    int key, value;
    Node* prev;
    Node* next;

    Node(int k, int v) {
        key = k;
        value = v;
        prev = nullptr;
        next = nullptr;
    }
};


Why store the key as well as the value?

Suppose the cache is full and we evict the LRU node.

We need its key to remove its corresponding entry from the HashMap:

mp.erase(node->key);


Without storing the key in the node, we'd have to search the HashMap to identify the corresponding key.

Step 2. Define the LRUCache class
Let's declare our variables.

class LRUCache {
public:
    int cap;

    unordered_map<int, Node*> mp;

    Node* head;
    Node* tail;
};


Remember:
- cap stores maximum capacity.
- mp maps a key to its DLL node.
- head and tail are dummy nodes


Step 3. Implement the constructor
LRUCache(int capacity) {
    cap = capacity;

    head = new Node(-1, -1);
    tail = new Node(-1, -1);

    head->next = tail;
    tail->prev = head;
}


Initially:
HEAD     <->   TAIL


Empty cache. Both dummy nodes are connected.


Notice that we're using -1, -1 for dummy nodes. These are not actual cache entries.


Step 4. Implement deleteNode()



void deleteNode(Node* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}


This removes a node from the DLL without deleting the allocated memory.

We'll delete the memory when appropriate during eviction.



Step 5. Implement insertAfterHead()


void insertAfterHead(Node* node) {
    Node* temp = head->next;

    node->next = temp;
    node->prev = head;

    head->next = node;
    temp->prev = node;
}


This inserts the node immediately after HEAD.

Notice that we never traversed the linked list to put the element. We only changed pointers.

That's why insertion takes O(1).



2. Now implement get(key)

Recall what get() must do:
1. Check whether the key exists in the HashMap.
2. If it doesn't exist, return -1.
3. If it exists, retrieve its corresponding DLL node.
4. Move that node to the front because it has just been accessed.
5. Return its value.

Implementation

int get(int key) {

    if(mp.find(key) == mp.end()) {
        return -1;
    }

    Node* node = mp[key];

    int ans = node->value;

    deleteNode(node);
    insertAfterHead(node);

    return ans;
}



Let's understand each part.

Part A: Check whether key exists
if(mp.find(key) == mp.end()) {
    return -1;
}


If the key isn't present, return -1.

Average time complexity: O(1).

Part B: Get the corresponding node
Node* node = mp[key];


Remember our HashMap:
unordered_map<int, Node*> mp;


It stores the address of the DLL node.

So we directly obtain that node.

Part C: Save the value
int ans = node->value;


We save the value before moving the node.

Part D: Update usage order
deleteNode(node);
insertAfterHead(node);


First remove it from its current position.

Then insert it immediately after HEAD.

This makes it the most recently used node.

Part E: Return the value
return ans;


That's it!


Step 6. Implement put(key, value)
First, understand what put() needs to handle.

There are three possible situations:
1. Key already exists.
2. Key doesn't exist, and cache has available space.
3. Key doesn't exist, and cache is full.
Let's handle them one by one.

Case 1: Key already exists
Suppose our cache contains:
HEAD <-> 10 <-> 20 <-> 30 <-> TAIL


We execute:
put(20, 200);


Key 20 already exists.

What should happen?
- Update its value from 20 to 200.
- Move it to the front because it was just accessed/updated.

Result:
HEAD <-> 20 <-> 10 <-> 30 <-> TAIL


Implementation:

if(mp.find(key) != mp.end()) {

    Node* node = mp[key];

    node->value = value;

    deleteNode(node);
    insertAfterHead(node);
}


Notice that we don't create a new node.

We reuse the existing node.


Case 2: Key doesn't exist, and space is available
Suppose capacity = 3.

Current cache:
HEAD <-> 10 <-> 20 <-> TAIL


We execute:
put(30, 300);

Key 30 doesn't exist, and we have available space.

So:
1. Create a new node.
2. Insert it after HEAD.
3. Add its address to the HashMap.
Node* node = new Node(key, value);

insertAfterHead(node);

mp[key] = node;

Result:
HEAD <-> 30 <-> 10 <-> 20 <-> TAIL


Case 3: Key doesn't exist, and cache is full
This is the most important case.

Suppose capacity = 3.

Current cache:
HEAD <-> 30 <-> 20 <-> 10 <-> TAIL


We execute:
put(40, 400);


But capacity is already full.

Which node should we remove?

Node 10, because it is closest to TAIL and is the least recently used.

We can directly access it:
Node* lru = tail->prev;


Then:
mp.erase(lru->key);

deleteNode(lru);

delete lru;


Let's understand these three statements:
Statement	                 Purpose
mp.erase(lru->key)	         Remove key from HashMap
deleteNode(lru)	             Disconnect node from DLL
delete lru	                 Free allocated memory

After eviction, insert the new node at the front and update the HashMap.


Node* node = new Node(key, value);

insertAfterHead(node);

mp[key] = node;

Result:
HEAD <-> 40 <-> 30 <-> 20 <-> TAIL

Step 7. Complete put() implementation

Now let's combine the three cases: 

void put(int key, int value) {

    // Case 1: Key already exists
    if(mp.find(key) != mp.end()) {

        Node* node = mp[key];

        node->value = value;

        deleteNode(node);
        insertAfterHead(node);

        return;
    }

    // Case 2 and 3: Key doesn't exist

    if(mp.size() == cap) {

        Node* lru = tail->prev;

        mp.erase(lru->key);

        deleteNode(lru);
        delete lru;
    }

    Node* node = new Node(key, value);

    insertAfterHead(node);

    mp[key] = node;
}