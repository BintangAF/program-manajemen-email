#include <iostream>
#include <string>
#include <ctime>

using namespace std;

const int MAX_EMAILS = 30;
const int HASH_SIZE = 20; // ukuran tabel hash
const int MAX_CHILDREN    = 5;  // maks subfolder per folder
const int MAX_FOLDER_EMAILS = 30; // maks email per folder

struct Email{
    string title;
    string subject;
    string content;
    string datetime;
    time_t timestamp;
    string folder; 
};

// Node untuk chaining (linked list di tiap slot)
struct HashNode {
    int emailIndex;   // index email di array emails[]
    HashNode* next;
};

// Hash Table berisi array of pointer ke HashNode
struct HashTable {
    HashNode* slots[HASH_SIZE];
};

// ===================== STRUCT TREE NODE =====================

struct TreeNode {
    string folderName;
    int emailIndices[MAX_FOLDER_EMAILS]; // index email[] yang ada di folder ini
    int emailCount;

    TreeNode* children[MAX_CHILDREN];
    int childCount;
    TreeNode* parent; // pointer ke parent, untuk navigasi naik
};

// ===================== EMAILS FUNCTIONS =====================

int isEmailEmpty(int count);
void addEmail(Email emails[], int &count, const string &title, const string &subject, const string &content, int &activeEmail);
void deleteEmail(int &activeEmail, Email emails[], int &count);
void displayAllEmail(Email emails[], int count, int activeEmail);
void displayAnEmail(int activeEmail, Email emails[], int count);
void nextEmail(int &activeEmail, int count);
void prevEmail(int &activeEmail, int count);
void sortEmailsBubbleBySubject(Email emails[], int count);
void sortEmailsSelectionByTimestamp(Email emails[], int count);
void sortEmailsInsertionByTitle(Email emails[], int count);

void searchEmail(Email emails[], int count, const string &keyword);
string toLowerCase(const string &str);

// ===================== HASH TABLE FUNCTIONS =====================

void initHashTable(HashTable &ht);
int hashFunction(const string &subject);
void hashInsert(HashTable &ht, int emailIndex, const string &subject);
void hashDelete(HashTable &ht, int emailIndex, const string &subject);
void hashUpdateIndices(HashTable &ht, int deletedIndex);
void hashSearchBySubject(HashTable &ht, Email emails[], int count, const string &keyword);
void displayHashTable(HashTable &ht, Email emails[]);
void freeHashTable(HashTable &ht);


// ===================== TREE FUNCTIONS =====================

TreeNode* createFolderNode(const string &name, TreeNode* parent);
TreeNode* addSubFolder(TreeNode* parent, const string &name);
TreeNode* findFolder(TreeNode* root, const string &name);
void addEmailToFolder(TreeNode* folder, int emailIndex, Email emails[]);
void removeEmailFromFolder(TreeNode* folder, int emailIndex);
void updateFolderIndices(TreeNode* node, int deletedIndex);
void displayFolderTree(TreeNode* node, int depth);
void displayEmailsInFolder(TreeNode* folder, Email emails[]);
void freeTree(TreeNode* node);

// ===================== FOLDER MENU =====================

void folderMenu(TreeNode* root, TreeNode* &activeFolder, Email emails[], int emailCount, int activeEmail);


int main(){
    Email emails[MAX_EMAILS];
    int emailCount = 0;
    int activeEmail = -1;

    // Inisialisasi hash table
    HashTable ht;
    initHashTable(ht);

    // Inisialisasi folder tree dengan struktur default
    TreeNode* folderRoot = createFolderNode("My Emails", nullptr);
    addSubFolder(folderRoot, "Inbox");
    addSubFolder(folderRoot, "Sent");
    addSubFolder(folderRoot, "Spam");    

    TreeNode* activeFolder = folderRoot; // folder aktif awalnya root        

    cout << "Selamat datang di Sistem Manajemen Email!" << endl;    

    int n = 0;

    do
    {                        
        cout << endl;
        cout << "=== MENU EMAIL ===" << endl;
        cout << "Email aktif: " << (activeEmail != -1 ? emails[activeEmail].subject : "Tidak ada") << " ";
        cout << (activeEmail != -1 ? emails[activeEmail].datetime : "") << " [" << (activeEmail != -1 ? emails[activeEmail].folder : "Tidak ada") << "]" << endl;
        cout << "Folder aktif: " << (activeFolder ? activeFolder->folderName : "Tidak ada") << " " << endl;    
        cout << "1. Buat Email" << endl;
        cout << "2. Hapus Email" << endl;
        cout << "3. Pindah Email" << endl;
        cout << "4. Tampilkan Detail Email" << endl;
        cout << "5. Tampilkan Daftar Email" << endl;
        cout << "6. Cari Email" << endl;
        cout << "7. Tampilkan Hash Table" << endl;
        cout << "8. Masuk Menu Folder Tree" << endl;
        cout << "9. Keluar" << endl;
        cout << "Pilih Opsi: ";
        cin >> n;
        cin.ignore();        
        system("clear");
        
       
        if (n == 1) {            
            string title, subject, content;
            cout << "Masukkan judul email: ";
            getline(cin, title);
            cout << "Masukkan subjek email: ";
            getline(cin, subject);
            cout << "Masukkan konten email: ";
            getline(cin, content);

            // Tambah email, lalu insert ke hash table
            addEmail(emails, emailCount, title, subject, content, activeEmail);
            hashInsert(ht, activeEmail, subject);
            addEmailToFolder(activeFolder, activeEmail, emails); // otomatis masuk ke folder aktif

        } else if (n == 2) {
            if(isEmailEmpty(emailCount)) {
                cout << "Email kosong. Silakan tambahkan email terlebih dahulu." << endl;
            } else {                
                // Simpan folder asli SEBELUM menghapus (penting!)
                TreeNode* emailFolder = findFolder(folderRoot, emails[activeEmail].folder);
                if (emailFolder == nullptr) {
                    cout << "Folder email tidak ditemukan. Error!" << endl;
                } else {
                    // Simpan subject sebelum deleteEmail menggeser array
                    string deletedSubject = emails[activeEmail].subject;
                    
                    // Hapus dari hash table dulu
                    hashDelete(ht, activeEmail, deletedSubject);
                    // Hapus dari folder yang benar
                    removeEmailFromFolder(emailFolder, activeEmail);
                    
                    int deletedIndex = activeEmail;
                    
                    // Hapus email dari array (ini akan menggeser semua index!)
                    deleteEmail(activeEmail, emails, emailCount);
                    
                    // Update indices di hash table
                    hashUpdateIndices(ht, deletedIndex);
                    // Update indices di seluruh tree
                    updateFolderIndices(folderRoot, deletedIndex);
                    
                    // JANGAN ubah activeFolder - tetap di folder yang sama
                    // User akan melihat folder yang sama tanpa email yang dihapus
                    // Jika ingin update activeEmail ke email baru, tetap di emailFolder
                    if (activeEmail >= 0 && activeEmail < emailCount) {
                        // activeEmail masih valid, tetap gunakan email baru di index yang sama
                        activeFolder = emailFolder;
                    } else {
                        // Jika activeEmail sudah -1 (tidak ada email), tetap di emailFolder
                        activeFolder = emailFolder;
                    }
                    
                    cout << "Email berhasil dihapus." << endl;
                }
            }

        } else if (n == 3) {            
            if(isEmailEmpty(emailCount)) {
                cout << "Email kosong. Silakan tambahkan email terlebih dahulu." << endl;
            } else {
                int direction;
                cout << "Pilih arah (1 untuk next, 2 untuk prev): ";
                cin >> direction;
                if (direction == 1) {
                    nextEmail(activeEmail, emailCount);
                } else if (direction == 2) {
                    prevEmail(activeEmail, emailCount);
                } else {
                    cout << "Arah tidak valid." << endl;
                }
            }

        } else if (n == 4) {            
            displayAnEmail(activeEmail, emails, emailCount);

        } else if (n == 5) {            
            displayAllEmail(emails, emailCount, activeEmail);

        } else if (n == 6) {
            if(isEmailEmpty(emailCount)) {
                cout << "Email kosong. Silakan tambahkan email terlebih dahulu." << endl;
            } else {
                string keyword;
                cout << "Masukkan kata kunci pencarian: ";
                getline(cin, keyword);

                // Pilih metode search
                cout << "Metode search:" << endl;
                cout << "1. Linear Search (cari di semua field)" << endl;
                cout << "2. Hash Search (cari by subject, lebih cepat)" << endl;
                int searchOpt;
                cout << "Pilih opsi: ";
                cin >> searchOpt;
                cin.ignore();

                if (searchOpt == 1) {
                    searchEmail(emails, emailCount, keyword);
                } else if (searchOpt == 2) {
                    hashSearchBySubject(ht, emails, emailCount, keyword);
                }
            }
        } else if (n == 7) {
            displayHashTable(ht, emails);
            
        } else if (n == 8) {
            folderMenu(folderRoot, activeFolder, emails, emailCount, activeEmail);

        } else if (n == 9) {
            freeHashTable(ht); // bebaskan memori sebelum keluar
            cout << "Keluar dari sistem. Terima kasih!" << endl;
            break;
        } else {
            cout << "Opsi tidak valid. Silakan pilih opsi yang benar." << endl;
            continue;
        }
        
    } while (n != 9);
    
}

// ------------------------------ Email Stack Functions ------------------------------

int isEmailEmpty(int count) {
    return count == 0 ? 1 : 0;
}

void addEmail(Email emails[], int &count, const string &title, const string& subject, const string& content, int &activeEmail) {
    if (count >= MAX_EMAILS) {
        cout << "Kapasitas email penuh!" << endl;
        return;
    }
    
    emails[count].title = title;
    emails[count].subject = subject;
    emails[count].content = content;

    time_t now = time(nullptr);
    emails[count].timestamp = now;
    
    tm localTime;
    localtime_r(&now, &localTime);
    char timeBuf[50];
    strftime(timeBuf, sizeof(timeBuf), "%D %T", &localTime);
    emails[count].datetime = timeBuf;

    activeEmail = count;
    count++;
}

void sortEmailsBubbleBySubject(Email emails[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (emails[j].subject > emails[j + 1].subject) {
                Email temp = emails[j];
                emails[j] = emails[j + 1];
                emails[j + 1] = temp;
            }
        }
    }
}

void sortEmailsSelectionByTimestamp(Email emails[], int count) {
    for (int i = 0; i < count - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < count; j++) {
            if (emails[j].timestamp < emails[minIndex].timestamp) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            Email temp = emails[i];
            emails[i] = emails[minIndex];
            emails[minIndex] = temp;
        }
    }
}

void sortEmailsInsertionByTitle(Email emails[], int count) {
    for (int i = 1; i < count; i++) {
        Email key = emails[i];
        int j = i - 1;
        while (j >= 0 && emails[j].title > key.title) {
            emails[j + 1] = emails[j];
            j--;
        }
        emails[j + 1] = key;
    }
}

string toLowerCase(const string &str) {
    string lower = str;
    for (char &c : lower) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return lower;
}

void deleteEmail(int &activeEmail, Email emails[], int &count) {
    if (isEmailEmpty(count)) {
        cout << "Tidak ada Email untuk dihapus" << endl;
        return;
    }
    
    if (activeEmail < 0 || activeEmail >= count) {
        cout << "Email aktif tidak valid" << endl;
        return;
    }
    
    cout << "Menghapus Email: " << emails[activeEmail].subject << endl;
    
    // Shift all elements after the deleted one
    for (int i = activeEmail; i < count - 1; i++) {
        emails[i] = emails[i + 1];
    }
    
    count--;
    
    // Adjust active email
    if (activeEmail >= count) {
        activeEmail = count - 1;
    }    
}

void displayAllEmail(Email emails[], int count, int activeEmail) {
    if(isEmailEmpty(count)) {
        cout << "Email kosong. Silakan tambahkan email terlebih dahulu." << endl;
        return;
    }
    
    cout << "Daftar Email: " << endl;
    cout << "Pilih sorting: " << endl;
    cout << "1. Bubble sort berdasarkan Subject" << endl;
    cout << "2. Selection sort berdasarkan Timestamp" << endl;
    cout << "3. Insertion sort berdasarkan Title" << endl;
    cout << "4. Tanpa sorting" << endl;

    int sortingOption = 0;
    cout << "Opsi: ";
    cin >> sortingOption;
    cin.ignore();

    // Buat salinan email untuk sorting
    Email sortedEmails[MAX_EMAILS];
    for (int i = 0; i < count; i++) {
        sortedEmails[i] = emails[i];
    }

    switch (sortingOption) {
        case 1:
            sortEmailsBubbleBySubject(sortedEmails, count);
            break;
        case 2:
            sortEmailsSelectionByTimestamp(sortedEmails, count);
            break;
        case 3:
            sortEmailsInsertionByTitle(sortedEmails, count);
            break;
        case 4:
            break;
        default:
            cout << "Opsi sorting tidak valid. Menampilkan tanpa sorting." << endl;
            break;
    }

    // Display the sorted list
    for (int i = 0; i < count; i++) {
        cout << (i + 1) << ". " << sortedEmails[i].title << " (" << sortedEmails[i].subject << ") - " << sortedEmails[i].datetime;
        if (sortedEmails[i].timestamp == emails[activeEmail].timestamp) {
            cout << " (Aktif)";
        }
        cout << " [" << sortedEmails[i].folder << "]"; // tampilkan folder email
        cout << endl;
    }
}

void displayAnEmail(int activeEmail, Email emails[], int count) {    
    if(isEmailEmpty(count)) {
        cout << "Email kosong. Silakan tambahkan email terlebih dahulu." << endl;
        return;    
    }
    
    if (activeEmail < 0 || activeEmail >= count) {
        cout << "Email aktif tidak valid" << endl;
        return;
    }

    cout << "Title: " << emails[activeEmail].title << endl;
    cout << "Subject: " << emails[activeEmail].subject << endl;
    cout << "Datetime: " << emails[activeEmail].datetime << endl;                          
    cout << "Folder: " << emails[activeEmail].folder << endl;
    cout << "Content: " << emails[activeEmail].content << endl;
}

void nextEmail(int &activeEmail, int count) {
    if (activeEmail >= 0 && activeEmail < count - 1) {
        activeEmail++;
    } else if (count > 0) {
        activeEmail = 0;  // kembali ke awal
    }
}

void prevEmail(int &activeEmail, int count) {
    if (activeEmail > 0) {
        activeEmail--;
    } else if (count > 0) {
        activeEmail = count - 1;  // kembali ke akhir
    }
}

void searchEmail(Email emails[], int count, const string &keyword) {
    string keywordLower = toLowerCase(keyword);
    cout << "Hasil pencarian untuk keyword: " << keyword << endl;
    bool found = false;
    int no = 0;

    for (int i = 0; i < count; i++) {
        string titleLower = toLowerCase(emails[i].title);
        string subjectLower = toLowerCase(emails[i].subject);
        string contentLower = toLowerCase(emails[i].content);

        if (titleLower.find(keywordLower) != string::npos ||
            subjectLower.find(keywordLower) != string::npos ||
            contentLower.find(keywordLower) != string::npos)
        {
            cout << ++no << ". " << emails[i].title << " (" << emails[i].subject << ") - " << emails[i].datetime << " [" << emails[i].folder << "]" << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Tidak ada email yang ditemukan." << endl;
    }
}

// ===================== HASH TABLE =====================

// Inisialisasi semua slot jadi NULL
void initHashTable(HashTable &ht) {
    for (int i = 0; i < HASH_SIZE; i++) {
        ht.slots[i] = nullptr;
    }
}

// Hash function: jumlahkan nilai ASCII tiap karakter subject, lalu modulo HASH_SIZE
int hashFunction(const string &subject) {
    int total = 0;
    for (char c : subject) {
        total += (int)c;
    }
    return total % HASH_SIZE;
}

// Masukkan email ke hash table berdasarkan subject-nya
void hashInsert(HashTable &ht, int emailIndex, const string &subject) {
    int slot = hashFunction(subject);

    // Buat node baru
    HashNode* newNode = new HashNode();
    newNode->emailIndex = emailIndex;
    newNode->next = nullptr;

    // Kalau slot kosong, langsung isi
    if (ht.slots[slot] == nullptr) {
        ht.slots[slot] = newNode;
    } else {
        // Collision! Sambungkan ke akhir linked list di slot ini
        HashNode* curr = ht.slots[slot];
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newNode;
    }
}

// Hapus email dari hash table berdasarkan subject dan emailIndex-nya
void hashDelete(HashTable &ht, int emailIndex, const string &subject) {
    int slot = hashFunction(subject);
    HashNode* curr = ht.slots[slot];
    HashNode* prev = nullptr;

    while (curr != nullptr) {
        if (curr->emailIndex == emailIndex) {
            // Ketemu, cabut dari linked list
            if (prev == nullptr) {
                ht.slots[slot] = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

// Setelah delete email di array, index email-email setelahnya bergeser -1
// Fungsi ini memperbaiki semua emailIndex di hash table
void hashUpdateIndices(HashTable &ht, int deletedIndex) {
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* curr = ht.slots[i];
        while (curr != nullptr) {
            if (curr->emailIndex > deletedIndex) {
                curr->emailIndex--;
            }
            curr = curr->next;
        }
    }
}

// Cari email berdasarkan keyword di subject, menggunakan hash table
void hashSearchBySubject(HashTable &ht, Email emails[], int count, const string &keyword) {
    string keywordLower = toLowerCase(keyword);
    int slot = hashFunction(keyword); // cari di slot yang sesuai keyword

    cout << "=== Hash Search: Mencari di slot " << slot << " ===" << endl;

    HashNode* curr = ht.slots[slot];
    bool found = false;
    int no = 0;

    while (curr != nullptr) {
        string subjectLower = toLowerCase(emails[curr->emailIndex].subject);
        if (subjectLower.find(keywordLower) != string::npos) {
            cout << ++no << ". " << emails[curr->emailIndex].title
                 << " (" << emails[curr->emailIndex].subject << ")"
                 << " - " << emails[curr->emailIndex].datetime << " [" << emails[curr->emailIndex].folder << "]" << endl;
            found = true;
        }
        curr = curr->next;
    }

    if (!found) {
        cout << "Tidak ditemukan di slot hash. Fallback ke linear search..." << endl;
        // Fallback ke linear search kalau tidak ketemu di slot
        searchEmail(emails, count, keyword);
    }
}

// Tampilkan isi hash table (untuk debugging / visualisasi)
void displayHashTable(HashTable &ht, Email emails[]) {
    cout << "=== Isi Hash Table ===" << endl;
    for (int i = 0; i < HASH_SIZE; i++) {
        cout << "Slot [" << i << "]: ";
        HashNode* curr = ht.slots[i];
        if (curr == nullptr) {
            cout << "kosong";
        }
        while (curr != nullptr) {
            cout << "[" << emails[curr->emailIndex].subject << "]";
            if (curr->next != nullptr) cout << " → ";
            curr = curr->next;
        }
        cout << endl;
    }
}

// Bebaskan semua memori hash table (penting! supaya tidak memory leak)
void freeHashTable(HashTable &ht) {
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* curr = ht.slots[i];
        while (curr != nullptr) {
            HashNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
        ht.slots[i] = nullptr;
    }
}

// ======================================================

// ===================== TREE FUNCTIONS =====================

// Buat node baru (seperti membuat folder baru)
TreeNode* createFolderNode(const string &name, TreeNode* parent = nullptr) {
    TreeNode* node    = new TreeNode();
    node->folderName  = name;
    node->emailCount  = 0;
    node->childCount  = 0;
    node->parent      = parent;
    for (int i = 0; i < MAX_CHILDREN; i++)    node->children[i]     = nullptr;
    for (int i = 0; i < MAX_FOLDER_EMAILS; i++) node->emailIndices[i] = -1;
    return node;
}

// Tambah subfolder ke dalam folder tertentu
TreeNode* addSubFolder(TreeNode* parent, const string &name) {
    if (parent->childCount >= MAX_CHILDREN) {
        cout << "Folder sudah penuh, tidak bisa tambah subfolder lagi." << endl;
        return nullptr;
    }
    // Cek duplikat nama
    for (int i = 0; i < parent->childCount; i++) {
        if (parent->children[i]->folderName == name) {
            cout << "Folder \"" << name << "\" sudah ada." << endl;
            return nullptr;
        }
    }
    TreeNode* newFolder = createFolderNode(name, parent);
    parent->children[parent->childCount++] = newFolder;
    cout << "Subfolder \"" << name << "\" berhasil dibuat di dalam \"" << parent->folderName << "\"." << endl;
    return newFolder;
}

// Cari folder berdasarkan nama (DFS - Depth First Search)
TreeNode* findFolder(TreeNode* root, const string &name) {
    if (root == nullptr) return nullptr;
    if (root->folderName == name) return root;

    for (int i = 0; i < root->childCount; i++) {
        TreeNode* result = findFolder(root->children[i], name);
        if (result != nullptr) return result;
    }
    return nullptr;
}

// Tambahkan email (by index) ke dalam folder tertentu
void addEmailToFolder(TreeNode* folder, int emailIndex, Email emails[]) {
    if (folder->emailCount >= MAX_FOLDER_EMAILS) {
        cout << "Folder penuh!" << endl;
        return;
    }
    folder->emailIndices[folder->emailCount++] = emailIndex;
    emails[emailIndex].folder = folder->folderName; // update field folder di email
    cout << "Email \"" << emails[emailIndex].subject
         << "\" dimasukkan ke folder \"" << folder->folderName << "\"." << endl;
}

// Hapus email dari folder (saat email dihapus dari sistem)
void removeEmailFromFolder(TreeNode* folder, int emailIndex) {
    for (int i = 0; i < folder->emailCount; i++) {
        if (folder->emailIndices[i] == emailIndex) {
            // Shift ke kiri
            for (int j = i; j < folder->emailCount - 1; j++) {
                folder->emailIndices[j] = folder->emailIndices[j + 1];
            }
            folder->emailCount--;
            return;
        }
    }
}

// Setelah delete email di array, index bergeser — update semua index di tree
void updateFolderIndices(TreeNode* node, int deletedIndex) {
    if (node == nullptr) return;

    for (int i = 0; i < node->emailCount; i++) {
        if (node->emailIndices[i] == deletedIndex) {
            // Hapus entry ini
            for (int j = i; j < node->emailCount - 1; j++) {
                node->emailIndices[j] = node->emailIndices[j + 1];
            }
            node->emailCount--;
            i--;
        } else if (node->emailIndices[i] > deletedIndex) {
            node->emailIndices[i]--; // index bergeser -1
        }
    }

    // Rekursif ke semua child
    for (int i = 0; i < node->childCount; i++) {
        updateFolderIndices(node->children[i], deletedIndex);
    }
}

// Tampilkan struktur tree (seperti tampilan folder di File Explorer)
// indent = spasi untuk menunjukkan kedalaman level
void displayFolderTree(TreeNode* node, int depth = 0) {
    if (node == nullptr) return;

    // Cetak indentasi berdasarkan kedalaman
    for (int i = 0; i < depth; i++) cout << "  ";
    cout << (depth == 0 ? "📁 " : "└─ 📁 ")
         << node->folderName
         << " (" << node->emailCount << " email)"
         << endl;

    // Rekursif ke semua child
    for (int i = 0; i < node->childCount; i++) {
        displayFolderTree(node->children[i], depth + 1);
    }
}

// Tampilkan semua email di dalam sebuah folder
void displayEmailsInFolder(TreeNode* folder, Email emails[]) {
    cout << "=== Email di folder \"" << folder->folderName << "\" ===" << endl;
    if (folder->emailCount == 0) {
        cout << "Folder kosong." << endl;
        return;
    }
    for (int i = 0; i < folder->emailCount; i++) {
        int idx = folder->emailIndices[i];
        cout << (i + 1) << ". [" << emails[idx].title << "] "
             << emails[idx].subject
             << " - " << emails[idx].datetime << endl;
    }
}

// Hapus seluruh tree dari memori (rekursif)
void freeTree(TreeNode* node) {
    if (node == nullptr) return;
    for (int i = 0; i < node->childCount; i++) {
        freeTree(node->children[i]);
    }
    delete node;
}

// ===================== FOLDER MENU =====================

void folderMenu(TreeNode* root, TreeNode* &activeFolder, Email emails[], int emailCount, int activeEmail) {
    int opt = 0;

    do {
        cout << endl;
        cout << "=== MENU FOLDER ===" << endl;
        cout << "Email aktif: " << (activeEmail != -1 ? emails[activeEmail].subject : "Tidak ada") << " ";
        cout << (activeEmail != -1 ? emails[activeEmail].datetime : "")  << " [" << (activeEmail != -1 ? emails[activeEmail].folder : "Tidak ada") << "]" << endl;
        cout << "Folder aktif: " << activeFolder->folderName << endl;
        cout << "1. Tampilkan struktur folder (tree)" << endl;
        cout << "2. Buat subfolder" << endl;
        cout << "3. Pindah ke subfolder" << endl;
        cout << "4. Naik ke folder induk" << endl;
        cout << "5. Cari Folder" << endl;        
        cout << "6. Lihat email di folder ini" << endl;
        cout << "7. Kembali ke menu utama" << endl;
        cout << "Pilih: ";
        cin >> opt;
        cin.ignore();
        system("clear");

        if (opt == 1) {
            displayFolderTree(root);

        } else if (opt == 2) {
            string name;
            cout << "Nama subfolder baru: ";
            getline(cin, name);
            addSubFolder(activeFolder, name);

        } else if (opt == 3) {
            if (activeFolder->childCount == 0) {
                cout << "Tidak ada subfolder di sini." << endl;
            } else {
                cout << "Subfolder:" << endl;
                for (int i = 0; i < activeFolder->childCount; i++) {
                    cout << (i + 1) << ". " << activeFolder->children[i]->folderName << endl;
                }
                int choice;
                cout << "Pilih subfolder: ";
                cin >> choice;
                cin.ignore();
                if (choice >= 1 && choice <= activeFolder->childCount) {
                    activeFolder = activeFolder->children[choice - 1];
                    cout << "Pindah ke folder: " << activeFolder->folderName << endl;
                } else {
                    cout << "Pilihan tidak valid." << endl;
                }
            }

        } else if (opt == 4) {
            if (activeFolder->parent == nullptr) {
                cout << "Sudah di root, tidak bisa naik lagi." << endl;
            } else {
                activeFolder = activeFolder->parent;
                cout << "Kembali ke folder: " << activeFolder->folderName << endl;
            }

        } else if (opt == 5) {
            string folderName;
            cout << "Nama folder yang dicari: ";
            getline(cin, folderName);
            TreeNode* foundFolder = findFolder(root, folderName);
            if (foundFolder) {
                activeFolder = foundFolder;
                cout << "Folder ditemukan: " << activeFolder->folderName << endl;
            } else {
                cout << "Folder tidak ditemukan." << endl;
            }
        } else if (opt == 6) {
            displayEmailsInFolder(activeFolder, emails);
        }

    } while (opt != 7);
}