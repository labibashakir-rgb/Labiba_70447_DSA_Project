 #include <iostream>
using namespace std;

// Student Node for Linked List
struct Student {
    int id;
    string name;
    int marks;
    Student* next;
};

// Stack Node for Undo Delete
struct StackNode {
    int id;
    string name;
    int marks;
    StackNode* next;
};

Student* head = NULL;
StackNode* top = NULL;

// PUSH (Stack)
void push(int id, string name, int marks) {
    StackNode* newNode = new StackNode;
    newNode->id = id;
    newNode->name = name;
    newNode->marks = marks;
    newNode->next = top;
    top = newNode;
}

// POP (Undo)
void pop() {

    if (top == NULL) {
        cout << "Nothing to undo\n";
        return;
    }

    Student* newStudent = new Student;

    newStudent->id = top->id;
    newStudent->name = top->name;
    newStudent->marks = top->marks;

    newStudent->next = head;
    head = newStudent;

    StackNode* temp = top;
    top = top->next;
    delete temp;

    cout << "Undo successful! Student restored.\n";
}

// Add Student
void addStudent() {

    Student* newStudent = new Student;

    cout << "Enter ID: ";
    cin >> newStudent->id;

    cout << "Enter Name: ";
    cin >> newStudent->name;

    cout << "Enter Marks: ";
    cin >> newStudent->marks;

    newStudent->next = NULL;

    if (head == NULL) {
        head = newStudent;
    }
    else {
        Student* temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newStudent;
    }

    cout << "Student added successfully\n";
}

// Display Students
void displayStudents() {

    if (head == NULL) {
        cout << "No records found\n";
        return;
    }

    Student* temp = head;

    while (temp != NULL) {

        cout << "ID: " << temp->id
             << " Name: " << temp->name
             << " Marks: " << temp->marks << endl;

        temp = temp->next;
    }
}

// Search Student (Linear Search)
void searchStudent() {

    int id;
    cout << "Enter ID to search: ";
    cin >> id;

    Student* temp = head;

    while (temp != NULL) {

        if (temp->id == id) {
            cout << "Student Found\n";
            cout << "Name: " << temp->name << endl;
            cout << "Marks: " << temp->marks << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "Student not found\n";
}

// Delete Student
void deleteStudent() {

    int id;
    cout << "Enter ID to delete: ";
    cin >> id;

    Student* temp = head;
    Student* prev = NULL;

    while (temp != NULL) {

        if (temp->id == id) {

            // Save in stack
            push(temp->id, temp->name, temp->marks);

            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            delete temp;

            cout << "Student deleted successfully\n";
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    cout << "Student not found\n";
}


void updateStudent() {

    int id;
    cout << "Enter ID to update: ";
    cin >> id;

    Student* temp = head;

    while (temp != NULL) {

        if (temp->id == id) {

            cout << "Enter new name: ";
            cin >> temp->name;

            cout << "Enter new marks: ";
            cin >> temp->marks;

            cout << "Student updated successfully\n";
            return;
        }

        temp = temp->next;
    }

    cout << "Student not found\n";
}
// Main Menu
int main() {

    int choice;

    while (true) {

       cout << "1. Add Student\n";
cout << "2. Display Students\n";
cout << "3. Search Student\n";
cout << "4. Delete Student\n";
cout << "5. Undo Delete\n";
cout << "6. Update Student\n";
cout << "7. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addStudent();
            break;

        case 2:
            displayStudents();
            break;

        case 3:
            searchStudent();
            break;

        case 4:
            deleteStudent();
            break;

        case 5:
            pop();
            break;
            
         case 6:
           updateStudent();
            break;

        case 7:
            return 0;

        default:
            cout << "Invalid choice\n";
        }
    }
}