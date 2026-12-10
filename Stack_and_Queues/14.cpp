Understand what the problem is asking
LFU stands for Least Frequently Used.

Just like LRU, we have a cache with a fixed capacity and two operations:
1. get(key) – Return the value associated with the key. If it doesn't exist, return -1.
2. put(key, value) – Insert a new key-value pair or update an existing one.

Suppose capacity = 3.
Operation 1
put(1, 10);
put(2, 20);
put(3, 30);


Our cache:
Key	Value	Frequency
1	10	        1
2	20	        1
3	30	        1

Every newly inserted key starts with frequency 1.

Operation 2
get(1);
get(1);
get(2);

Our cache:
Key	Value	Frequency
1	10	        3
2	20	        2
3	30	        1


Operation 3
Now execute:
put(4, 40);


Our cache is full.

Which key should we remove?
LFU eviction
Key 1
Frequency 3

Key 2
Frequency 2

Key 3
Frequency 1 — Evicted


New key 4 gets inserted.



Step 2. One important condition: What if frequencies are equal?
This is where LFU becomes interesting.

Suppose:
Key	Frequency
1	2
2	2
3	3

We have a tie between keys 1 and 2.

Which one should we remove?

The problem specifies:

If multiple keys have the same minimum frequency, evict the least recently used among them.

So frequency determines the eviction priority first, and recency breaks ties.

This means LFU combines two concepts:
- LFU: Least Frequently Used.
- LRU: Least Recently Used (only when frequencies are equal).

1. Two HashMaps + one frequency tracker

map<int, list<Node*>> freqList;
map<int, Node*> keyNode;

int minFreq;



Conceptually:
Variable	      Responsibility
freqList	      Frequency → DLL containing nodes with that frequency
keyNode           Key → Address of its corresponding node
minFreq	          Tracks the minimum frequency in the cache


We'll use unordered_map instead of map in our implementation to achieve average O(1) lookups.
2. Understand freqList
This is the most important part.

Suppose we have:
- Capacity = 3
- Key 1 has frequency 1.
- Key 2 has frequency 2.
- Key 3 has frequency 1.


Frequency buckets:  
Frequency 1:
minFreq = 1

             Node 1            Node 3
             Key 3            Key 1




Ordered by recency within this frequency group.


Frequency 2:
                   Node 2
                   Key 2


Notice something important:

Each frequency has its own separate DLL.

This solves two problems:
- We can directly access all keys having a particular frequency.
- Within that frequency, we maintain LRU order.      


If we need to evict a key, we look at freqList[minFreq] and remove its least recently used node.

3. Understand keyNode
unordered_map<int, Node*> keyNode;


This is similar to our LRU HashMap.

For example:

Key	Node address
1	Node A
2	Node B
3	Node C

We can directly find any node without traversing the frequency lists.

4. Why this architecture is powerful
Consider accessing key 1.

Its frequency changes from 1 to 2.

What happens?
1. Find Node 1 using keyNode.
2. Remove Node 1 from the frequency-1 DLL.
3. Increase its frequency to 2.
4. Insert Node 1 into the frequency-2 DLL.
5. Update minFreq if the old minimum-frequency bucket becomes empty.
Everything happens in O(1) average time.





5. Architecture we'll implement
Our LFU Cache design
                               keyNode

                               key → Node*


freqList
Frequency 1 → DLL
Frequency 2 → DLL
Frequency 3 → DLL

minFreq  ((tracks the minimum frequency in the cache))




Step 1. Understand the Node class: 

For LFU, we need one additional variable: frequency.

Why? Because every node must know how many times its key has been accessed.

Our Node class becomes:
class Node {
public:
    int key, value, freq;
    Node* prev;
    Node* next;

    Node(int k, int v) {
        key = k;
        value = v;
        freq = 1;

        prev = nullptr;
        next = nullptr;
    }
};



Why initialize frequency to 1?

Because every newly inserted key starts with frequency 1.




Step 2. Why do we need multiple DLLs?
This is the most important concept in LFU.

In LRU, we maintained one DLL:
HEAD <-> 1 <-> 2 <-> 3 <-> TAIL


But in LFU, nodes are grouped according to their frequency.

Let's take an example.

Capacity = 3.

We perform:
put(1, 10);
put(2, 20);
put(3, 30);

get(1);
get(1);
get(2);




Our frequencies become:
Key	Value	Frequency
1	10	        3
2	20	        2
3	30	        1




Now we organize them into separate DLLs.
LFU frequency buckets:

Frequency 1
minFreq = 1

HEAD     <->      Key 3    <->           TAIL



Frequency 2

HEAD      <->      Key 2       <->        TAIL



Frequency 3

HEAD    <->          Key 1       <->       TAIL




Notice:
- Frequency 1 has its own DLL.
- Frequency 2 has its own DLL.
- Frequency 3 has its own DLL.
Each DLL independently maintains recency order.

This is how we solve the tie-breaking condition.

For example, if keys 3 and 4 both have frequency 1:
Frequency 1:

HEAD <-> 4 <-> 3 <-> TAIL


Key 4 was accessed more recently.


If we need to evict a key with frequency 1, we remove key 3 because it is the least recently used within that frequency group.



Step 3. Understand our two HashMaps
Now let's understand the declarations from your video.

First: keyNode

unordered_map<int, Node*> keyNode;


It stores:

Key → Address of Node

Example:
Key 	Node

1	  Node A
2	  Node B
3	  Node C

We can directly find any node in O(1) average time.

Second: freqList

For our custom DLL implementation, we'll use:
unordered_map<int, DLL*> freqList;


It stores:

Frequency → Address of its DLL

Example:
Frequency	DLL

1	        DLL A
2	        DLL B
3	        DLL C

This lets us directly access the DLL corresponding to a frequency.



Step 4. Understand minFreq
One more variable:
int minFreq;


It tracks the minimum frequency currently present in our cache.

Why do we need it?

Suppose we have:
Frequency 1 → Keys 3, 4
Frequency 2 → Keys 1
Frequency 3 → Keys 2


If the cache is full and we need to evict something, we don't want to search through all frequency groups.

We directly access:
freqList[minFreq]


Then remove the LRU node from that DLL.

This is what helps us achieve O(1) average eviction.



Step 6. Implement the Node class
First, our Node class:
class Node {
public:
    int key, value, freq;
    Node* prev;
    Node* next;

    Node(int k, int v) {
        key = k;
        value = v;
        freq = 1;

        prev = nullptr;
        next = nullptr;
    }
};


The only difference from LRU is freq.

Every newly created node starts with frequency 1.



Step 7. Implement the DLL class
Here's an important difference from LRU.

In LFU, every frequency gets its own Doubly Linked List.

Therefore, instead of managing one DLL directly inside the cache, we'll create a separate DLL class.

It will contain:
class DLL {
public:
    Node* head;
    Node* tail;
};


Each DLL has its own dummy head and tail.


For example:
Frequency 1 → DLL
HEAD        <->        3         <->         4     <->     TAIL


Frequency 2 → DLL
HEAD      <->         1          <->         2       <->      TAIL



7.1 Constructor
DLL() {
    head = new Node(-1, -1);
    tail = new Node(-1, -1);

    head->next = tail;
    tail->prev = head;
}


Exactly like LRU.

Initially, every newly created DLL is empty.




7.2 addNode()
We need to insert a node immediately after HEAD.
void addNode(Node* node) {
    Node* temp = head->next;

    node->next = temp;
    node->prev = head;

    head->next = node;
    temp->prev = node;
}


This makes the node the most recently used within its frequency group.



7.3 removeNode()
We need to remove a given node from its current position.
void removeNode(Node* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}


Again, O(1).






7.4 isEmpty()
We also need to know whether a frequency's DLL has become empty.
bool isEmpty() {
    return head->next == tail;
}


Why?

Suppose frequency 1 contains only key 5.

We access key 5, so its frequency increases to 2.

After removing it from the frequency-1 DLL, that DLL becomes empty.

We need to know this because minFreq might need updating.



Step 8. Complete DLL class
Let's put everything together.



class DLL {
public:
    Node* head;
    Node* tail;

    DLL() {
        head = new Node(-1, -1);
        tail = new Node(-1, -1);

        head->next = tail;
        tail->prev = head;
    }

    // Insert node at MRU position
    void addNode(Node* node) {
        Node* temp = head->next;

        node->next = temp;
        node->prev = head;

        head->next = node;
        temp->prev = node;
    }

    // Remove a given node from DLL
    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    // Check whether DLL is empty
    bool isEmpty() {
        return head->next == tail;
    }

    // Return LRU node (closest to tail)
    Node* getLRUNode() {
        return tail->prev;
    }
};


Notice that getLRUNode() simply returns tail->prev, just like we did in LRU Cache.


Step 9. Understand how frequency movement works
This is where everything comes together.

Suppose:
Frequency 1: HEAD <-> 3 <-> 5 <-> TAIL
Frequency 2: HEAD <-> 1 <-> TAIL


Now we execute:
get(5);


What should happen?
1. Find key 5 using keyNode.
2. Remove node 5 from frequency 1.
3. Increase its frequency from 1 to 2.
4. Insert node 5 into frequency 2, immediately after HEAD.



Step 11. Create the LFUCache class
Remember the architecture we decided to follow from your video.

We'll maintain four variables:
class LFUCache {
public:
    int cap;
    int minFreq;

    unordered_map<int, Node*> keyNode;
    unordered_map<int, DLL*> freqList;
};


Let's understand each one.
Variable	      Stores	              Purpose
cap	              Integer	            Maximum cache capacity
minFreq	          Integer	            Minimum frequency currently present
keyNode	          Key → Node*	        Direct access to a node
freqList	      Frequency → DLL*	    Access the DLL for a frequency

Notice that we're using unordered_map instead of map.

Why?

Because we want O(1) average lookup rather than O(log n).



Step 12. Constructor
LFUCache(int capacity) {
    cap = capacity;
    minFreq = 0;
}


Initially:
- Cache is empty.
- Minimum frequency is 0.
- No frequency DLLs have been created.
When we insert our first key, its frequency will be 1, and minFreq will become 1.



Step 13. Understand updateFreq()


This function handles what happens whenever an existing key is accessed or updated.

Suppose we have:
Before accessing key 5

Frequency 1
HEAD         <->          3     <->             5       <->              TAIL




Frequency 2
HEAD         <->          1          <->           TAIL



Now execute:
get(5);


Key 5's frequency must increase from 1 to 2.

What should happen?
1. Remove Node 5 from frequency 1.
2. Check whether frequency 1 DLL became empty.
3. If it was the minimum frequency and is now empty, increment minFreq.
4. Increase Node 5's frequency.
5. Insert Node 5 into frequency 2 DLL.
Let's implement it.


13.1 Get the old frequency
int oldFreq = node->freq;


For Node 5:
oldFreq = 1


13.2 Remove the node from its old DLL
DLL* oldList = freqList[oldFreq];

oldList->removeNode(node);


Node 5 is now disconnected from frequency 1.
13.3 Update minFreq if necessary
This is the tricky part.
if(oldFreq == minFreq && oldList->isEmpty()) {
    minFreq++;
}


Why do we need this condition?

Suppose:
minFreq = 1

Frequency 1: [5]
Frequency 2: [1, 3]


We access key 5.

After removing it:
Frequency 1: EMPTY
Frequency 2: [1, 3]


Frequency 1 is empty, and it was our minimum frequency.

Therefore:
minFreq = 2;


But what if frequency 1 still contains another node?

Then we don't change minFreq.

Important: We only increment minFreq when the old minimum-frequency bucket becomes empty.



13.4 Increase the node's frequency
node->freq++;


Now Node 5 has frequency 2.


13.5 Find or create the new frequency DLL
if(freqList.find(node->freq) == freqList.end()) {
    freqList[node->freq] = new DLL();
}

If a DLL for frequency 2 doesn't exist, create one.

Otherwise, reuse the existing DLL.


13.6 Insert into the new frequency DLL
freqList[node->freq]->addNode(node);


Node 5 is inserted immediately after HEAD.

It becomes the most recently used node within frequency 2.




Step 14. Complete updateFreq()
Put everything together:

void updateFreq(Node* node) {

    // Store the node's current frequency
    int oldFreq = node->freq;

    // Get the DLL corresponding to old frequency
    DLL* oldList = freqList[oldFreq];

    // Remove node from its current frequency DLL
    oldList->removeNode(node);

    // If the minimum frequency DLL becomes empty,
    // the minimum frequency increases
    if(oldFreq == minFreq && oldList->isEmpty()) {
        minFreq++;
    }

    // Increase node's frequency
    node->freq++;

    // Create a new DLL if this frequency doesn't exist
    if(freqList.find(node->freq) == freqList.end()) {
        freqList[node->freq] = new DLL();
    }

    // Insert node at MRU position in the new frequency DLL
    freqList[node->freq]->addNode(node);
}


Step 16. Implement get(key)
What should get() do?
1. Check whether key exists.
2. If not, return -1.
3. Get its corresponding node.
4. Update its frequency using updateFreq().
5. Return its value.


int get(int key) {

    // Key doesn't exist
    if(keyNode.find(key) == keyNode.end()) {
        return -1;
    }

    // Get corresponding node
    Node* node = keyNode[key];

    // Increase frequency and update its DLL position
    updateFreq(node);

    return node->value;
}



Step 17. Implement put(key, value)
There are three cases, just like LRU.

Case 1: Key already exists
- Update its value.
- Increase its frequency.
- Move it to the corresponding frequency DLL.


if(keyNode.find(key) != keyNode.end()) {

    Node* node = keyNode[key];

    node->value = value;

    updateFreq(node);

    return;
}



Case 2: Cache is full

We must evict the LFU key.

If multiple keys have the same minimum frequency, remove the LRU one.

Remember:
- minFreq tells us which DLL to access.
- tail->prev gives us its LRU node.


if(keyNode.size() == cap) {

    DLL* list = freqList[minFreq];

    Node* lru = list->getLRUNode();

    keyNode.erase(lru->key);

    list->removeNode(lru);

    delete lru;
}


Case 3: Insert the new key

Every new key starts with frequency 1.


Node* node = new Node(key, value);

keyNode[key] = node;

if(freqList.find(1) == freqList.end()) {
    freqList[1] = new DLL();
}

freqList[1]->addNode(node);

// New key has frequency 1, so minimum frequency resets
minFreq = 1;


Step 18. Complete LFU Cache implementation



class Node {
public:
    int key, value, freq;
    Node* prev;
    Node* next;

    Node(int k, int v) {
        key = k;
        value = v;
        freq = 1;
        prev = nullptr;
        next = nullptr;
    }
};

class DLL {
public:
    Node* head;
    Node* tail;

    DLL() {
        head = new Node(-1, -1);
        tail = new Node(-1, -1);

        head->next = tail;
        tail->prev = head;
    }

    // Insert node at MRU position
    void addNode(Node* node) {
        Node* temp = head->next;

        node->next = temp;
        node->prev = head;

        head->next = node;
        temp->prev = node;
    }

    // Remove a given node
    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    // Check whether DLL is empty
    bool isEmpty() {
        return head->next == tail;
    }

    // Return LRU node
    Node* getLRUNode() {
        return tail->prev;
    }
};

class LFUCache {
public:
    int cap, minFreq;

    // Key -> Node address
    unordered_map<int, Node*> keyNode;

    // Frequency -> DLL address
    unordered_map<int, DLL*> freqList;

    LFUCache(int capacity) {
        cap = capacity;
        minFreq = 0;
    }

    // Increase frequency of an existing node
    void updateFreq(Node* node) {

        int oldFreq = node->freq;

        DLL* oldList = freqList[oldFreq];

        // Remove node from old frequency DLL
        oldList->removeNode(node);

        // Update minimum frequency if old bucket becomes empty
        if(oldFreq == minFreq && oldList->isEmpty()) {
            minFreq++;
        }

        // Increase frequency
        node->freq++;

        // Create new frequency DLL if needed
        if(freqList.find(node->freq) == freqList.end()) {
            freqList[node->freq] = new DLL();
        }

        // Insert at MRU position in new frequency DLL
        freqList[node->freq]->addNode(node);
    }

    int get(int key) {

        // Key doesn't exist
        if(keyNode.find(key) == keyNode.end()) {
            return -1;
        }

        Node* node = keyNode[key];

        // Update frequency and recency
        updateFreq(node);

        return node->value;
    }

    void put(int key, int value) {

        // Handle existing key
        if(keyNode.find(key) != keyNode.end()) {

            Node* node = keyNode[key];

            node->value = value;

            updateFreq(node);

            return;
        }

        // Handle full capacity
        if(keyNode.size() == cap) {

            DLL* list = freqList[minFreq];

            // Find LRU node within minimum frequency
            Node* lru = list->getLRUNode();

            // Remove from HashMap
            keyNode.erase(lru->key);

            // Remove from DLL and free memory
            list->removeNode(lru);
            delete lru;
        }

        // Insert new key with frequency 1
        Node* node = new Node(key, value);

        keyNode[key] = node;

        if(freqList.find(1) == freqList.end()) {
            freqList[1] = new DLL();
        }

        freqList[1]->addNode(node);

        // Every newly inserted key has frequency 1
        minFreq = 1;
    }
};
