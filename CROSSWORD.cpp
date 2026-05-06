#include <iostream>
#include <ctime>
#include <cstring>
#include <cstdlib>

using namespace std;


struct Node {
    bool end = false;
    Node* next[26] = { nullptr };
};

Node* makeNode() { return new Node(); }

void trieInsert(Node* root, const char* s) {
    Node* cur = root;
    for (int i = 0; s[i] != '\0'; i++) {
        char ch = s[i];
        int idx = ch - 'a';
        if (!cur->next[idx]) cur->next[idx] = makeNode();
        cur = cur->next[idx];
    }
    cur->end = true;
}

bool trieSearch(Node* root, const char* s) {
    Node* cur = root;
    for (int i = 0; s[i] != '\0'; i++) {
        char ch = s[i];
        int idx = ch - 'a';
        if (!cur->next[idx]) return false;
        cur = cur->next[idx];
    }
    return cur->end;
}

bool trieStartsWith(Node* root, const char* pref) {
    Node* cur = root;
    for (int i = 0; pref[i] != '\0'; i++) {
        char ch = pref[i];
        int idx = ch - 'a';
        if (!cur->next[idx]) return false;
        cur = cur->next[idx];
    }
    return true;
}

void freeTrie(Node* node) {
    if (!node) return;
    for (int i = 0; i < 26; ++i) freeTrie(node->next[i]);
    delete node;
}

void normalize(const char* input, char* output) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        char c = input[i];
        if (c >= 'A' && c <= 'Z') {
            output[j++] = c + 32;   // uppercase -> lowercase
        }
        else if (c >= 'a' && c <= 'z') {
            output[j++] = c;  // lowercase -> keep
        }
        // ignore everything else
    }
    output[j] = '\0';
}

int rnd(int a, int b) {
    return a + rand() % (b - a + 1);
}

// Simple string array structure
struct StringArray {
    char** data;
    int size;
    int capacity;
};

StringArray* createStringArray(int initialCapacity) {
    StringArray* arr = new StringArray;
    arr->data = new char* [initialCapacity];
    arr->size = 0;
    arr->capacity = initialCapacity;
    return arr;
}

void pushBack(StringArray* arr, const char* str) {
    if (arr->size >= arr->capacity) {
        // Resize
        int newCapacity = arr->capacity * 2;
        char** newData = new char* [newCapacity];
        for (int i = 0; i < arr->size; i++) {
            newData[i] = arr->data[i];
        }
        delete[] arr->data;
        arr->data = newData;
        arr->capacity = newCapacity;
    }

    arr->data[arr->size] = new char[strlen(str) + 1];
    strcpy(arr->data[arr->size], str);
    arr->size++;
}

void freeStringArray(StringArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        delete[] arr->data[i];
    }
    delete[] arr->data;
    delete arr;
}

// Simple grid structure
struct Grid {
    char** data;
    int size;
};

Grid* createGrid(int size) {
    Grid* grid = new Grid;
    grid->size = size;
    grid->data = new char* [size];
    for (int i = 0; i < size; i++) {
        grid->data[i] = new char[size + 1];
        grid->data[i][size] = '\0';
    }
    return grid;
}

void freeGrid(Grid* grid) {
    for (int i = 0; i < grid->size; i++) {
        delete[] grid->data[i];
    }
    delete[] grid->data;
    delete grid;
}


int main() {
    srand(time(0));

    // small sample 
    const char* allWords[] = {
        "apple", "pear", "peach", "grape", "melon", "kiwi", "berry", "lime", "lemon",
        "world", "hello", "learn", "share", "code", "task", "tree", "trie"
    };
    int wordCount = sizeof(allWords) / sizeof(allWords[0]);

    // Normalize words
    StringArray* normalizedWords = createStringArray(wordCount);
    for (int i = 0; i < wordCount; i++) {
        char normalized[100];
        normalize(allWords[i], normalized);
        pushBack(normalizedWords, normalized);
    }

    // build trie
    Node* trie = makeNode();
    for (int i = 0; i < normalizedWords->size; i++) {
        trieInsert(trie, normalizedWords->data[i]);
    }

    cout << "CROSSWORD GAME\n";
    cout << "Choose level: 1) Easy (8x8, words <=5)  2) Hard (10x10, words <=8)\n";
    int lvl = 1;

    while (1) {
        if (!(cin >> lvl)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number: ";
            continue;
        }
        else if (lvl < 1 || lvl > 2) {
            cout << "Invalid choice. Enter 1, 2 .\n";
            continue;
        }
        else {
            break;
        }
    }

    int gridN = (lvl == 2 ? 10 : 8);
    int maxLen = (lvl == 2 ? 8 : 5);

    // build pool of allowed words
    StringArray* pool = createStringArray(normalizedWords->size);
    for (int i = 0; i < normalizedWords->size; i++) {
        if ((int)strlen(normalizedWords->data[i]) <= maxLen) {
            pushBack(pool, normalizedWords->data[i]);
        }
    }

    if (pool->size == 0) {
        cout << "No words for selected level.\n";
        freeTrie(trie);
        freeStringArray(normalizedWords);
        freeStringArray(pool);
        return 0;
    }

    char name[100];
    cout << "Enter your name: ";
    cin >> ws;
    cin.getline(name, 100);

    int score = 0;
    char play = 'y';

    while (play != 'n') {
        // pick random secret from pool
        const char* secret = pool->data[rnd(0, pool->size - 1)];

        // prepare grid
        Grid* grid = createGrid(gridN);
        for (int r = 0; r < gridN; ++r) {
            for (int c = 0; c < gridN; ++c) {
                grid->data[r][c] = 'a' + rnd(0, 25);
            }
        }

        // place word horizontally or vertically
        bool horizontal = (rnd(0, 1) == 0);
        int L = (int)strlen(secret);

        if (horizontal) {
            int row = rnd(0, gridN - 1);
            int start = rnd(0, gridN - L);
            for (int i = 0; i < L; ++i) {
                grid->data[row][start + i] = secret[i];
            }
        }
        else {
            int col = rnd(0, gridN - 1);
            int start = rnd(0, gridN - L);
            for (int i = 0; i < L; ++i) {
                grid->data[start + i][col] = secret[i];
            }
        }

        // show grid
        cout << "\nGrid:\n";
        for (int r = 0; r < gridN; r++) {
            for (int c = 0; c < gridN; c++) {
                cout << ' ' << grid->data[r][c];
            }
            cout << '\n';
        }

        // simple hint sequence
        int hints = 0;
        while (true) {
            cout << "\nOptions: 1) Guess  2) Hint  3) Give up\nChoice: ";
            int ch;
            while (1) {
                if (!(cin >> ch)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Please enter a number: ";
                    continue;
                }
                else if (ch < 1 || ch > 3) {
                    cout << "Invalid choice. Enter 1, 2 or 3 .\n";
                    continue;
                }
                else {
                    break;
                }
            }

            if (ch == 2) {
                ++hints;
                if (hints == 1) {
                    cout << "Hint: length = " << L << '\n';
                }
                else if (hints == 2) {
                    cout << "Hint: first letter = " << secret[0] << '\n';
                }
                else {
                    cout << "Hint: last letter = " << secret[L - 1] << '\n';
                }
            }
            else if (ch == 3) {
                cout << "The word was: " << secret << '\n';
                break;
            }

            cout << "Enter guess: ";
            char guess[100];
            cin >> guess;

            char normalizedGuess[100];
            normalize(guess, normalizedGuess);

            if (strcmp(normalizedGuess, secret) == 0) {
                cout << "Correct! +1\n";
                ++score;
                break;
            }
            else {
                cout << "Wrong, try again.\n";
            }
        }

        freeGrid(grid);

        bool flag = false;
        while (!flag) {
            cout << "Play again? (y/n): ";
            cin >> play;

            if (play == 'y' || play == 'n') {
                flag = true;
            }
            else {
                cout << "invalid choice" << endl;
                cin.clear();
                cin.ignore(1000, '\n');
                flag = false;
            }
        }
    }

    cout << name << ", your final score: " << score << '\n';

    // Cleanup
    freeTrie(trie);
    freeStringArray(normalizedWords);
    freeStringArray(pool);

    return 0;
}