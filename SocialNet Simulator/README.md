# 🧠 SocialNet Simulator (COL106 Long Assignment 2)

## 📘 Introduction
This project implements a **Social Network Simulator (SocialNet)** using custom-built data structures in **C++**.  
It models a simple backend for a social network where users can:
- Add other users and form friendships,
- View and suggest friends,
- Upload posts that are stored efficiently using an AVL Tree,
- And check degrees of separation between users.

The project combines **Graphs**, **AVL Trees**, and **Hash Maps** to simulate key backend components of a social networking system.

---

## 🧩 Data Structures Used

### 1️⃣ Graph (Adjacency List)
- **Type:** Undirected Graph (represented using adjacency lists)
- **Implementation:** Custom `graph` class
- **Components:**
  - Each user is a **vertex (node)**.
  - Each friendship is an **undirected edge** between two users.
  - Implemented using a `vector<g_node*> list` where each node maintains a linked list of friends.
- **Usage in project:**
  - To represent users and friendships.
  - To list and suggest friends.
  - To compute **degrees of separation** using **Breadth-First Search (BFS)**.

---

### 2️⃣ AVL Tree (Balanced Binary Search Tree)
- **Type:** Self-balancing Binary Search Tree
- **Implementation:** Custom `AVLTree` class
- **Purpose:** To store posts by each user efficiently.
- **Key idea:**
  - Each post is stored with a **timestamp** (as key) and **content** (as value).
  - AVL ensures **O(log N)** insertion and traversal for posts.
  - Posts are stored in chronological order and printed in reverse for “recent first”.

- **Usage in project:**
  - For each user, one AVL tree stores all their posts.
  - Operations:
    - `insert(timestamp, content)` — adds a post.
    - `postorderTraversal()` — retrieves posts in reverse order (newest first).
  - Ensures efficient and sorted management of user-generated content.

---

### 3️⃣ Hash Map (C++ STL `unordered_map`)
- **Type:** Hash Table
- **Implementation:** `unordered_map<string, int> map`
- **Purpose:** To associate each username with its corresponding index in the user list.
- **Usage:**
  - Provides O(1) lookup for checking if a user exists.
  - Enables quick mapping between usernames and their graph vertices.

---

## 🧱 Code Structure Overview

The program consists of **three main files**:

### 1️⃣ **main.cpp**
- Contains the main command loop and input parsing logic.
- Handles commands like:
  - `ADD_USER`, `ADD_FRIEND`, `LIST_FRIENDS`, `SUGGEST_FRIENDS`,
  - `DEGREE_OF_SEPERATION`, `ADD_POST`, `OUTPUT_POSTS`, `EXIT`.
- Uses helper functions like `toUpper()` for case-insensitivity.
- Delegates actual functionality to the **graph** class.

---

### 2️⃣ **graph.h**
Implements the **graph-based social network** logic.  
Each user and their relationships are managed here.

#### Key Components:
- `class g_node`
  - Represents a single user (vertex).
  - Stores `name`, `next` pointer (linked list of friends), and a counter `m`.

- `class graph`
  - Stores:
    - `vector<g_node*> list` — all users.
    - `vector<AVLTree> post_v` — parallel list of AVL trees (for each user’s posts).
    - `unordered_map<string, int> map` — to map usernames to indices.
  - Implements:
    - `insert()` — Adds a user.
    - `add_friend()` — Establishes friendship.
    - `list_friends()` — Lists all friends alphabetically.
    - `suggest_friends()` — Suggests friends based on mutuals.
    - `dos()` — Computes degree of separation (BFS).
    - `add_post()` and `outpost()` — Manage posts using AVL trees.

#### Algorithms Used:
- **Sorting of friends:** Maintained alphabetically during insertion using ASCII comparison.
- **Friend Suggestion:** Counts mutual friends using BFS and hash maps.
- **Degree of Separation:** Implemented via **Breadth-First Search (BFS)** traversal.

---

### 3️⃣ **avltree.h**
Implements a complete **AVL Tree** structure to store and retrieve posts efficiently.

#### Key Components:
- `struct Node`
  - Stores `key` (timestamp), `content` (post), `height`, and pointers `left`, `right`.

- `class AVLTree`
  - Maintains a balanced BST of posts.
  - Functions:
    - `insert(int key, string content)` — Inserts new post with balancing.
    - `leftRotate()` and `rightRotate()` — For maintaining AVL balance.
    - `getBalance()` — Returns balance factor for rotations.
    - `postorderTraversal()` — Prints posts in **reverse chronological** order.
    - `deleteNode()` — Deletes post if needed.
  - **Sorting Behavior:**
    - Posts are primarily sorted by timestamp.
    - If contents are numeric, they are compared numerically (not lexicographically).
    - Case-insensitive comparisons for uniform behavior.

---

## ⚙️ Compilation Instructions

### **Using Terminal / Shell**
1. Place all files (`main.cpp`, `graph.h`, `avltree.h`) in the same folder.
2. Open terminal and navigate to that folder.
3. Compile using:
   ```bash
   g++ -std=c++17 main.cpp -o socialnet
   ```
4. Run the simulator:
   ```bash
   ./socialnet
   ```

To run commands from a text file:
```bash
./socialnet < input.txt
```

---

## 💻 Command Reference

Below are the supported commands and their usage.

### 1️⃣ **ADD_USER <username>**
Adds a new user to the system.
```
ADD_USER U1
```
Output:
```
---Username U1 created successfully ---
```

---

### 2️⃣ **ADD_FRIEND <username1> <username2>**
Creates a bidirectional friendship between two users.
```
ADD_FRIEND U1 U2
```
Output:
```
---Both are friends now ---
```

---

### 3️⃣ **LIST_FRIENDS <username>**
Displays all friends of a user, sorted alphabetically.
```
LIST_FRIENDS U1
```
Output:
```
---Friends of U1 are - U2 U3
```

---

### 4️⃣ **SUGGEST_FRIENDS <username> <N>**
Recommends up to `N` potential friends based on mutual friends count.
```
SUGGEST_FRIENDS U1 3
```
Output:
```
--- Suggested friends for U1: DAVID (2 mutual friends) EMMA (1 mutual friends)
```

---

### 5️⃣ **DEGREE_OF_SEPERATION <username1> <username2>**
Finds the shortest friendship path length between two users.
```
DEGREE_OF_SEPERATION U1 U3
```
Output:
```
--- Degree of separation is 2 ---
```

If no connection exists:
```
--- There does not exist any type of connection between them ---
```

---

### 6️⃣ **ADD_POST <username> "<post content>"**
Adds a new post for a user. Stored in AVL Tree by timestamp.
```
ADD_POST U1 My first post!
```
Output:
```
--- Content uploaded successfully ---
```

---

### 7️⃣ **OUTPUT_POSTS <username> <N>**
Outputs the most recent `N` posts (reverse chronological order).  
If `N = -1`, displays all posts.
```
OUTPUT_POSTS U1 2
```
Output Example:
```
--- Recently uploaded contents are ---
My second post!
My first post!
---Done---
```

---

### 8️⃣ **EXIT**
Terminates the simulator.
```
EXIT
```
Output:
```
---Program ends---
```

---

## 🧠 Features Summary

| Feature | Data Structure | Purpose |
|----------|----------------|----------|
| User Management | Graph + Hash Map | Store and locate users |
| Friendship | Graph | Maintain bidirectional edges |
| Friend Suggestion | Graph + Hash Map | Find mutual friends efficiently |
| Posts | AVL Tree | Store posts in balanced order by timestamp |
| Post Retrieval | AVL Tree | Retrieve recent posts efficiently |
| Degree of Separation | Graph (BFS) | Compute shortest connection path |

---

## 🧪 Example Input File (`input.txt`)
```bash
ADD_USER U1
ADD_USER U2
ADD_USER U3
ADD_FRIEND U1 U2
ADD_FRIEND U2 U3
LIST_FRIENDS U1
SUGGEST_FRIENDS U1 2
ADD_POST U1 Hello everyone!
ADD_POST U1 Enjoying COL106!
OUTPUT_POSTS U1 2
DEGREE_OF_SEPERATION U1 U3
EXIT
```

## 📤 Expected Output
```
---Username U1 created successfully ---
---Username U2 created successfully ---
---Username U3 created successfully ---
---Both are friends now ---
---Both are friends now ---
---Friends of U1 are - U2
--- Suggested friends for U1: U3 (1 mutual friends)
--- Content uploaded successfully---
--- Content uploaded successfully---
--- Recently uploaded contents are ---
Enjoying COL106!
Hello everyone!
---Done---
--- Degree of separation is 2 ---
---Program ends---
```

---
## ⚙️ Compilation Instructions

### **Using Terminal / Shell**
1. Place all files (`main.cpp`, `graph.h`, `avltree.h`, `run.sh`) in the same folder.  
2. Open terminal and navigate to that folder.

### **Option 1 — Compile Manually**
```bash
g++ -std=c++17 main.cpp -o socialnet
./socialnet

To run commands from a text file:

./socialnet < input.txt


⸻

⚙️ Option 2 — Using Run Script (Recommended ✅)

To simplify compilation and execution, a run.sh script is provided.
This script automatically:
	•	Compiles all necessary files with g++ -std=c++17
	•	Runs the simulator (./socialnet)
	•	Can also take input from a file (e.g., input.txt)

Steps to Use:
	1.	Make the script executable:

chmod +x run.sh


	2.	Run it:

./run.sh
```

## 👨‍💻 Code Design Philosophy
- **No use of STL Graph or Tree containers** — all data structures are manually implemented.
- **Case-insensitive usernames** — ensures consistent access regardless of input format.
- **Efficient performance** — Graph operations: O(V + E), AVL insert/search: O(log N).
- **Stable sorting** for both text and numeric posts.
- **Unique timestamps** ensured by offsetting duplicate time values.

---

## 👨‍🎓 Author
**Name:** Bharmal Bhakar  
**Course:** COL106 — Data Structures (IIT Delhi)  
**Assignment:** Long Assignment 2 — *SocialNet Simulator*  
**Language:** C++

---

## 🏁 End of README
