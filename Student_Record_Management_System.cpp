/**************************************************************************************************\
 * Project Title : Student Management System                                                       *
 * Course/Domain : Data Structures and Algorithms (DSA)                                            *
 * Description   : This project implements a comprehensive Student Management System using         *
 *                 multiple data structures including Linked Lists, Stacks, Queues, Dynamic        *
 *                 Arrays, and AVL Trees. It provides functionalities for student registration,    *
 *                 record management, fee tracking, undo operations, and convocation nomination.   *
 *                                                                                                 *
 * Developed By  : Muhammad Habib (SAP ID: 62669)                                                  * 
 *                 Awais Nasir   (SAP ID: 67373)                                                   *
 *                 Abu Huraira   (SAP ID: 63581)                                                   *
 *                                                                                                 *
 * Purpose       : Created as an academic project to demonstrate practical applications of         *
 *                 core data structures and algorithms in managing real-world student records.     *
 *                 This header serves as a professional record of authorship for future reference. *
 *                                                                                                 *
 * Instructor: Dr. Muhammad Sajid Qureshi                                                          *
 \**************************************************************************************************/

#include<iostream> // This header file is for input/output operations
#include<string> // This header file is for string operations
#include<limits>  // This header file is for numeric limits
using namespace std; // This allows us to use standard library names without prefixing them with std::
class Student_Management_System // This is our main class for the Student Management System
{
private: 
  //Here we have Student information
    struct Student // This is our Student structure
    {
        int id;  
        string name; 
        int age; 
        float cgpa; 
        float fee_paid=0; 
        float fee_due=0; 
    };
    //This is our Linked list node
    struct ListNode
    {
        Student data; 
        ListNode* next; 
    };
    ListNode* head; // This is the head pointer for the linked list
     //This is our  Dynamic array
    Student* studentArray;
    int arraySize; // This is the current size of the array
    int arrayCapacity; // This is the capacity of the array
    //This is our  Stack node
    struct StackNode
    {
        Student data; // Here is the student data
        StackNode* next; // Here is the pointer to the next node in the stack
    };
    StackNode* stackTop; // This is the top pointer for the stack
    //This is our  Queue node
    struct QueueNode
    {
        Student data; 
        QueueNode* next;
    };
    QueueNode* front; // This is the front pointer for the queue
    QueueNode* rear; // This is the rear pointer for the queue
    //This is our  Binary Search Tree node for CGPA
    struct TreeNode
{
    Student data;
    TreeNode* left; // pointer to left child
    TreeNode* right; // pointer to right child
    int height;   // new field for AVL balancing
};
    TreeNode* cgpaRoot; // This is the root pointer for the CGPA tree 
public:
    //These are our constructor and destructor
    Student_Management_System(); //
    ~Student_Management_System(); //

    //These are our  main functions
    void Add_Student();  
    void Delete_Student(); 
    void Search_Student();  // Search student by ID
    void Display_Students();  
   

    //These are our  extra features
    void Show_Menu();   
    void Clear_Screen();  // This function clears the console screen
    void Exit_System();  
    void Login_System();   // Login system for authentication
    void Undo_Last_Delete(); 
    void Register_Student_Add_to_System(); // Register student and add to system
    void Add_Fee_Details();  
    void Display_Fee_Details(); 
    void Nominate_Student_Convocation2025(); // Nominate students with CGPA > 2.5 for convocation

    //These are our utility functions
    
    void List_Size();  // Display size of linked list
   //These are for CGPA display options
    void Display_CGPA_Inorder(TreeNode* root);  // Inorder traversal
    void Display_CGPA_Preorder(TreeNode* root);  // Preorder traversal
    void Display_CGPA_Postorder(TreeNode* root);  // Postorder traversal
    
    // AVL Tree Functions for CGPA
     TreeNode* Insert_CGPA(TreeNode* root, Student s); // Inserts a node into the AVL tree 
     void Display_CGPA(); 
     TreeNode* Delete_CGPA(TreeNode* root, float cgpa,int id);   // Deletes a node from the AVL tree
     int getHeight(TreeNode* node);                     
     int getBalance(TreeNode* node);                    
     TreeNode* leftRotate(TreeNode* x);     // Performs left rotation on the AVL tree            
     TreeNode* rightRotate(TreeNode* y);     // Performs right rotation on the AVL tree            
     void freeAVL(TreeNode* root);                       
};
Student_Management_System::Student_Management_System()  // This is our constructor
{
head=nullptr;
studentArray=nullptr;
arraySize=0;
arrayCapacity=50;  
studentArray = new Student[arrayCapacity];  
stackTop=nullptr;
front=nullptr;
rear=nullptr;
cgpaRoot=nullptr;
}
Student_Management_System::~Student_Management_System() // This is our destructor
{
    // Free dynamic array
    delete[] studentArray;

    // Free linked list
    ListNode* ltemp = head;
    while(ltemp != nullptr)
     {
        ListNode* next = ltemp->next;
        delete ltemp;
        ltemp = next;
    }

    // Free stack
    StackNode* stemp = stackTop;
    while(stemp != nullptr) 
    {
        StackNode* next = stemp->next;
        delete stemp;
        stemp = next;
    }

    // Free queue
    QueueNode* qtemp = front;
    while(qtemp != nullptr)
     {
        QueueNode* next = qtemp->next;
        delete qtemp;
        qtemp = next;
    }

    // Free AVL tree
    freeAVL(cgpaRoot);
}
void Student_Management_System::freeAVL(TreeNode* root)  // This function frees the AVL tree nodes
{
    if(root == nullptr) return;
    freeAVL(root->left);
    freeAVL(root->right);
    delete root;
}
void Student_Management_System::Show_Menu() // This function displays the main menu
{
    cout<<"+========================================================================================+\n";
    cout<<"||                                                                                      ||\n";
    cout<<"||                           WELCOME TO STUDENT MANAGEMENT SYSTEM                       ||\n";
    cout<<"||                                                                                      ||\n";
    cout<<"+========================================================================================+\n";
    cout<<"||--------------------------------------------------------------------------------------||\n";
    cout<<"||  [1]  Add Student                        ||  [9]   Nominate Student for Convocation  ||\n";
    cout<<"||                                          ||        2025                              ||\n";
    cout<<"||  [2]  Delete Student                     ||  [10]  Display Fee Details               ||\n";
    cout<<"||                                          ||                                          ||\n";
    cout<<"||  [3]  Search Student                     ||  [11]  Show List Size                    ||\n";
    cout<<"||                                          ||                                          ||\n";
    cout<<"||  [4]  Display All Students               ||  [12]  Clear Screen                      ||\n";
    cout<<"||                                          ||                                          ||\n";
    cout<<"||  [5]  Display CGPA (Inorder/Pre/Post)    ||  [13]  Exit System                       ||\n";
    cout<<"||                                          ||                                          ||\n";
    cout<<"||  [6]  Register Student (Queue)           ||  [14]  Show Menu                         ||\n";
    cout<<"||                                          ||                                          ||\n";
    cout<<"||  [7]  Undo Last Delete (Stack)           ||                                          ||\n";
    cout<<"||                                          ||                                          ||\n";
    cout<<"||  [8]  Add Fee Details                    ||                                          ||\n";
    cout<<"||--------------------------------------------------------------------------------------||\n";
    cout<<"+========================================================================================+\n";
    cout<<"\n Enter your choice: ";
}
void Student_Management_System::Login_System() // This function handles the login system
{
    string username,password;
    const string correctUser="admin";   // Hardcoded correct username 
    const string correctPass="12345";   // Hardcoded correct password
   cout<<"\n";
   cout<<"+**********************************************************+\n";
   cout<<"*                                                          *\n";
   cout<<"*              WELCOME TO STUDENT MANAGEMENT SYSTEM        *\n";
   cout<<"*                                                          *\n";
   cout<<"*                        LOGIN PORTAL                      *\n";
   cout<<"*                                                          *\n";
   cout<<"+**********************************************************+\n\n";
    bool valid=false;
    // Username validation
    cout<<"Enter Username: ";
    getline(cin,username); 
    while(!valid) // loop until valid username
    {
        valid=true;
        // Empty or too long
        if(username.empty()||username.length()>=15) // check length
        {
            valid=false;
        }
       // Only allow letters and digits (no special chars except underscore)
        for(char c:username)
        {
            if(!((c>='a'&&c<='z')|| 
                 (c>='A'&&c<='Z')||
                 (c>='0'&&c<='9'))) // check valid chars
            {
                valid=false;
                break;
            }
        }
       if(!valid) // if invalid
        {
            cout<<"Invalid username! Use only letters, digits,  max 15 characters: ";
            getline(cin,username); // re prompt for username
        }
    }
    // Reset for password validation
    valid=false;
    cout<<"Enter Password: ";
    getline(cin,password);
    while(!valid)
    {
        valid=true;
        // Empty or too long
        if(password.empty()||password.length()>=20) // check length
        {
            valid=false;
        }
       // Allow letters, digits, and special characters like @#$%
        for(char c:password)
        {
            if(!((c>='a'&&c<='z')||
                 (c>='A'&&c<='Z')||
                 (c>='0'&&c<='9')||
                 c=='@'||c=='#'||c=='$'||c=='%')) // check valid chars
            {
                valid=false;
                break;
            }
        }
       if(!valid)
        {
            cout<<"Invalid password. Use letters, digits, or @#$%, max 20 characters: ";
            getline(cin,password); // re prompt for password
        }
    }
    // Credential check loop
    while(username!=correctUser||password!=correctPass) // while credentials incorrect
    {
        cout<<"Invalid credentials. Please try again.\n\n";
        cout<<"Enter Username: ";
        getline(cin,username);
        cout<<"Enter Password: ";
        getline(cin,password);
    }
    cout<<"\nLogin successful! Welcome, "<<username<<".\n";
}
void Student_Management_System::Add_Student() // Abu Huraira (SAP ID: 63581) // This function adds a new student to the linked list
{
    Student s;
    // ID
    cout<<"Enter Student ID: ";
    while(!(cin>>s.id))
    {
        cout<<"Invalid input. Please enter a number for ID: ";
        cin.clear();
        cin.ignore(10000,'\n');
    }
    // Check for duplicate ID in linked list
    ListNode* temp=head;
    while(temp!=nullptr) // Here traverse the list
    {
        if(temp->data.id==s.id)
        {
            cout<<"A student with ID "<<s.id<<" already exists. Cannot add duplicate.\n";
            cin.ignore(numeric_limits<streamsize>::max(),'\n'); // clear buffer
            return;
        }
        temp=temp->next; // move to next
    }
    // Name
    cout<<"Enter Student Name: ";
    cin.ignore();
    getline(cin,s.name);
    bool valid=false;
    while(!valid)
    {
        valid=true;
        if(s.name.empty()||s.name.length()>=20) // check for length
        {
            valid=false;
        }
        for(char c:s.name)
        {
            if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||c==' ')) // check for valid characters
            {
                valid=false; // invalid character
                break;
            }
        }
        if(!valid)
        {
            cout<<"Invalid name! Please enter only English letters (A-Z, a-z) and spaces, max 20 characters: ";
            getline(cin,s.name); //Here  re prompt for name
        }
    }
    // Age
    cout<<"Enter Student Age: ";
    while(!(cin>>s.age)) // input validation for Age
    {
        cout<<"Invalid input. Please enter a number for Age: ";
        cin.clear();
        cin.ignore(10000,'\n');
    }
    // CGPA
    cout<<"Enter Student CGPA: ";
    while(!(cin>>s.cgpa)) // input validation for CGPA
    {
        cout<<"Invalid input. Please enter a valid CGPA (number): ";
        cin.clear();
        cin.ignore(10000,'\n');
    }
    // Clear leftover newline before returning to menu
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    // Add to linked list
    ListNode* newNode=new ListNode; // Here create new node
    newNode->data=s;
    newNode->next=nullptr;
    if(head==nullptr) // Here check if list is empty
    {
        head=newNode; // set as head if list is empty
    }
    else
    {
        ListNode* temp=head;
        while(temp->next!=nullptr) // Here traverse to end
        {
            temp=temp->next; // move to next
        }
        temp->next=newNode; // insert at end
    }
    // Insert into CGPA tree
    cgpaRoot=Insert_CGPA(cgpaRoot,s); 
    cout<<"\n STUDENT ADDED SUCCESSFULLY"<<endl; // Here display success message
}
void Student_Management_System::Display_Students() // This function displays all students in the linked list
{
    if(head==nullptr) // Here check if list is empty
    {
        cout<<"No students available to display."<<endl;
        return;
    }
    cout<<"--- Student Records ---"<<endl;
    ListNode* temp=head;
    while(temp!=nullptr) // Here traverse the linked list
    {
        // Display student details
        cout<<"ID: "<<temp->data.id<<endl;
        cout<<"Name: "<<temp->data.name<<endl;
        cout<<"Age: "<<temp->data.age<<endl; 
        cout<<"CGPA: "<<temp->data.cgpa<<endl;
        cout<<"-----------------------"<<endl;
        temp=temp->next; // move to next
    }
}
void Student_Management_System::Delete_Student()// Abu Huraira (SAP ID: 63581) // This function deletes a student by ID
{
    if(head==nullptr) // Here check if list is empty
    {
        cout<<"No students available to delete."<<endl;
        return; // exit function
    }

    int inputId; // Here is declaring inputId
    cout<<"Enter Student ID to delete: ";
    while(!(cin>>inputId)) // Here is an input validation
    {
        cout<<"Invalid input! Please enter a number for ID: ";
        cin.clear(); // clear error flag
        cin.ignore(10000,'\n'); // clear input buffer
    }
    cin.ignore(numeric_limits<streamsize>::max(),'\n'); // clear buffer

    ListNode* temp=head;
    ListNode* prev=nullptr;
    bool found=false; // Here is a flag to check if student found

    while(temp!=nullptr) // Here traverse the linked list
    {
        if(temp->data.id==inputId) // Here check if student found
        {
            found=true; // Here if student found

            // Save values before deleting
            float deleteCgpa=temp->data.cgpa;
            int deleteNodeId=temp->data.id;   // distinct name, no shadowing

            // Push deleted student onto stack for undo
            StackNode* newStackNode = new StackNode;
            newStackNode->data = temp->data;
            newStackNode->next = stackTop;
            stackTop = newStackNode;

            // Remove from linked list
            if(prev==nullptr)
                head=temp->next; // deleting head node
            else
                prev->next=temp->next; 
            delete temp;
            cout<<"Student deleted successfully (pushed to stack for undo)"<<endl;
            // Remove from AVL tree using CGPA + ID
            cgpaRoot=Delete_CGPA(cgpaRoot, deleteCgpa, deleteNodeId);
            break;
        }
        prev=temp;
        temp=temp->next;
    }
    if(!found) // If student with inputId not found
    {
        cout<<"Student with ID "<<inputId<<" not found"<<endl;
    }
}
void Student_Management_System::Search_Student() // Muhammad Habib (SAP ID: 62669) // This function searches for a student by ID
{
    if(head==nullptr) // Here check if list is empty
    {
        cout<<"No students available to search."<<endl;
        return;
    }
    int searchId; // Here is declaring searchId
    cout<<"Enter Student ID to search: ";
    while(!(cin>>searchId)) // Here check while input is not a number
    {
        cout<<"Invalid input. Please enter a number for ID: ";
        cin.clear();
        cin.ignore(10000,'\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(),'\n'); // clear buffer
    ListNode* temp=head;
    bool found=false;
    while(temp!=nullptr) // Here traverse the list
    {
        if(temp->data.id==searchId) // Here check if found
        {
            found=true; // Here if found equals true
            cout<<"--- Student Found ---"<<endl; // display details
            cout<<"ID: "<<temp->data.id<<endl;
            cout<<"Name: "<<temp->data.name<<endl;
            cout<<"Age: "<<temp->data.age<<endl;
            cout<<"CGPA: "<<temp->data.cgpa<<endl;
            cout<<"---------------------"<<endl;
            break;
        }
        temp=temp->next; // move to next
    }
    if(!found) // Here check if not found
    {
        cout<<"Student with ID "<<searchId<<" not found "<<endl; // not found
    }
}
void Student_Management_System::Add_Fee_Details()  // This function adds fee details for a student by ID
{
    if(head==nullptr) // Here check if list is empty
    {
        cout<<"No students available! Please add students first"<<endl;
        return;
    }
    int searchId; // Here is declaring searchId
    cout<<"Enter Student ID to add fee details: ";
    while(!(cin>>searchId)) // Here is an input validation
    {
        cout<<"Invalid input. Please enter a number for ID: ";
        cin.clear();
        cin.ignore(10000,'\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(),'\n'); // clear buffer
    ListNode* temp=head; 
    bool found=false;
    while(temp!=nullptr) // Here traverse the list
    {
        if(temp->data.id==searchId) // Here check if student found
        {
            found=true;
            //  Block duplicate fee entries
            if(temp->data.fee_paid!=0||temp->data.fee_due!=0) // Here check if fee details already exist
            {
                cout<<"Fee details already exist for student ID "<<searchId<<endl;
                return;
            }
            cout<<"Enter Fee Paid: ";
            while(!(cin>>temp->data.fee_paid)) // Here is an input validation
            {
                cout<<"Invalid input. Please enter a valid number for Fee Paid: "; // Here is an input validation
                cin.clear();  // clear error flag
                cin.ignore(10000,'\n'); // clear buffer
            }
            cout<<"Enter Fee Due: ";
            while(!(cin>>temp->data.fee_due)) // Here is an input validation
            {
                cout<<"Invalid input. Please enter a valid number for Fee Due: ";
                cin.clear();
                cin.ignore(10000,'\n');
            }
            cin.ignore(numeric_limits<streamsize>::max(),'\n'); // clear buffer
            cout<<"Fee details added successfully for student ID "<<searchId<<"."<<endl;
            break;
        }
        temp=temp->next;
    }
    if(!found) // Here check if student not found
    {
        cout<<"Student with ID "<<searchId<<" not found."<<endl;
    }
}
void Student_Management_System::Display_Fee_Details() // Awais Nasir (SAP ID: 67373) // This function displays fee details of all students
{
    if(head==nullptr) // Here check if list is empty
    {
        cout<<"No students available to display fee details."<<endl;
        return;
    }
    cout<<"\n--- Fee Details of Students ---"<<endl;
    ListNode* temp=head;
    while(temp!=nullptr) // Here traverse the linked list
    {
        cout<<"ID: "<<temp->data.id<<endl;
        cout<<"Name: "<<temp->data.name<<endl;
        cout<<"Fee Paid: "<<temp->data.fee_paid<<endl;
        cout<<"Fee Due: "<<temp->data.fee_due<<endl;
        cout<<"--------------------------------"<<endl;
        temp=temp->next; // Here move to next
    }
}
void Student_Management_System::Undo_Last_Delete() // This function undoes the last deleted student
{
    if(stackTop==nullptr) // Here check if stack is empty
    {
        cout<<"No deleted student to undo."<<endl;
        return;
    }
    // Pop the last deleted student from stack
    Student s = stackTop->data;
    StackNode* tempStack=stackTop;
    stackTop=stackTop->next;
    delete tempStack;
    // Re-insert into linked list
    ListNode* newNode=new ListNode;
    newNode->data=s;
    newNode->next=nullptr;
    if(head==nullptr) // if list is empty
    {
        head=newNode; // set as head
    }
    else // traverse to end and insert
    {
        ListNode* temp=head;
        while(temp->next!=nullptr) // traverse to end
        {
            temp=temp->next; // move to next
        }
        temp->next=newNode;
    }
    // Re-insert into CGPA tree
    cgpaRoot=Insert_CGPA(cgpaRoot,s);
    cout<<"Undo successful. Student with ID "<<s.id<<" restored."<<endl;
}
void Student_Management_System::Register_Student_Add_to_System() // This function handles student registration and adding to system
{
    int option; 
    cout<<"\n--- Registration Menu ---"<<endl;
    cout<<"[1] Register a new student"<<endl;
    cout<<"[2] Add existing registered student to system"<<endl;
    cout<<"Enter your choice: ";
    cin>>option; // input choice
    if(option==1) // Register new student
    {
        Student s;
        cout<<"Enter Student ID: ";
        while(!(cin>>s.id)) // input validation
        {
            cout<<"Invalid input. Please enter a valid number for ID: ";
            cin.clear();
            cin.ignore(10000,'\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        //  Duplicate check directly inside function
        bool duplicate = false;
        // check linked list
        ListNode* ltemp=head;
        while(ltemp!=nullptr) // traverse linked list
        {
            if(ltemp->data.id==s.id) // check for duplicate
            {
                duplicate=true;
                break;
            }
            ltemp=ltemp->next;
        }
        // check queue
        QueueNode* qtemp=front;
        while(qtemp!=nullptr&&!duplicate) // traverse queue
        {
            if(qtemp->data.id==s.id)
            {
                duplicate=true;
                break;
            }
            qtemp=qtemp->next;
        }
        if(duplicate) // if duplicate found
        {
            cout<<"Duplicate ID found. Student with ID "<<s.id<<" already exists."<<endl;
            return;
        }
    cout<<"Enter Student Name: ";
    cin.ignore();
    getline(cin,s.name); // input name
    bool valid=false;
    while(!valid)
    {
        valid=true;
        if(s.name.empty()||s.name.length()>=20) // length check
        {
            valid=false;
        }
        for(char c:s.name)
        {
            if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||c==' ')) // char check
            {
                valid=false;
                break;
            }
        }
        if(!valid) 
        {
            cout<<"Invalid name! Please enter only English letters (A-Z, a-z) and spaces, max 20 characters: ";
            getline(cin,s.name);
        }
    }
        cout<<"Enter Student Age: ";
        while(!(cin>>s.age)) // input validation
        {
            cout<<"Invalid input. Please enter a valid number for Age: ";
            cin.clear();
            cin.ignore(10000,'\n');
        }
        cout<<"Enter Student CGPA: ";
        while(!(cin>>s.cgpa)) // input validation
        {
            cout<<"Invalid input. Please enter a valid number for CGPA: ";
            cin.clear();
            cin.ignore(10000,'\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        //  Enqueue student
        QueueNode* newNode=new QueueNode;
        newNode->data=s;
        newNode->next=nullptr;
        if(rear==nullptr) // if queue is empty
        {
            front=rear=newNode; // set front and rear
        }
        else
        {
            rear->next=newNode;
            rear=newNode;
        }
        cout<<"Student registered (added to queue)."<<endl;
    }
    else if(option==2) // Add existing registered student to system
    {
        if(front==nullptr) // check if queue is empty
        {
            cout<<"No registered students available in queue."<<endl;
            cin.ignore(numeric_limits<streamsize>::max(),'\n'); // clear buffer
            return;
        }
        QueueNode* temp = front; 
        cout<<"\n--- Student Pending Registration ---"<<endl;
        cout<<"ID: "<<temp->data.id<<endl;
        cout<<"Name: "<<temp->data.name<<endl;
        cout<<"Age: "<<temp->data.age<<endl;
        cout<<"CGPA: "<<temp->data.cgpa<<endl;
        cout<<"------------------------------------"<<endl;
        char choice;
        cout<<"Do you want to add this student to the system? (y/n): ";
        cin>>choice;
        if(choice=='y'||choice=='Y')
        {
            // Duplicate check before adding to system
            bool duplicate=false;
            ListNode* ltemp=head;
            while(ltemp!=nullptr)
            {
                if(ltemp->data.id==temp->data.id)
                {
                    duplicate=true;
                    break;
                }
                ltemp=ltemp->next;
            }
            if(duplicate) // if duplicate found
            {
                cout<<"Duplicate ID found! Student with ID "<<temp->data.id<<" already exists in system"<<endl;
            }
            else
            {
                // Add to linked list
                ListNode* newNode=new ListNode;
                newNode->data=temp->data;
                newNode->next=nullptr;
                if(head==nullptr)
                {
                    head=newNode; // set as head if list is empty
                }
                else
                {
                    ListNode* curr=head;
                    while(curr->next!=nullptr)
                    {
                        curr=curr->next;
                    }
                    curr->next=newNode;
                }
                // Add to CGPA tree
                cgpaRoot=Insert_CGPA(cgpaRoot, temp->data);
                cout<<"Student successfully added to system."<<endl;
            }
        }
        else
        {
            cout<<"Student discarded. Not added to system."<<endl;
        }
        // Remove from queue
        front=front->next;
        if(front==nullptr)  // if queue is now empty
        rear=nullptr;
        delete temp;
    }
    else
    {
        cout<<"Invalid choice  Please select 1 or 2 "<<endl; // invalid choice
    }
}
void Student_Management_System::Nominate_Student_Convocation2025() // Muhammad Habib (SAP ID: 62669) // This function nominates students with CGPA > 2.5 for convocation
{
    // Copy data from linked list into dynamic array
    arraySize=0; // reset size
    ListNode* temp=head;
    while(temp!=nullptr) // traverse linked list
    {
        // Resize array if needed
        if(arraySize==arrayCapacity) // check capacity
        {
            arrayCapacity=(arrayCapacity==0) ? 1 : arrayCapacity*2; // double capacity
            Student* newArray=new Student[arrayCapacity];
            for(int i=0;i<arraySize;i++)
            {
                newArray[i]=studentArray[i];
            }
            delete[] studentArray;
            studentArray=newArray;
        }
        // Copy student from linked list to array
        studentArray[arraySize++]=temp->data;
        temp=temp->next;
    }
    //  Display eligible students
    if(arraySize==0) // no students
    {
        cout<<"No students available in the system!"<<endl;
        return;
    }
    cout<<"\n--- Eligible Students for Convocation 2025 (CGPA > 2.5) ---"<<endl;
    bool found=false;
    for(int i=0;i<arraySize;i++) // traverse array
    {
        if(studentArray[i].cgpa>2.5) // eligibility check by cgpa greater than 2.5
        {
            cout<<"ID: "<<studentArray[i].id<<endl;
            cout<<"Name: "<<studentArray[i].name<<endl;
            cout<<"Age: "<<studentArray[i].age<<endl;
            cout<<"CGPA: "<<studentArray[i].cgpa<<endl;
            cout<<"-----------------------------------------------------------"<<endl;
            found=true;
        }
    }
    if(!found) // if no eligible students found 
    {
        cout<<"No students eligible for convocation (CGPA > 2.5)."<<endl;
    }
}
void Student_Management_System::Display_CGPA() // Awais Nasir (SAP ID: 67373) // This function displays CGPA in chosen order
{
    if(cgpaRoot==nullptr) // check if tree is empty
    {
        cout<<"No CGPA records available."<<endl;
        return;
    }
    int choice;
    cout<<"Choose order to display CGPA:"<<endl;
    cout<<"1. Inorder"<<endl;
    cout<<"2. Preorder"<<endl;
    cout<<"3. Postorder"<<endl;
    cout<<"Enter choice: ";
    // Input validation: ensure numeric choice
    while(!(cin>>choice)) // while input is not a number
    {
        cout<<"Invalid input! Please enter a number (1, 2, or 3): ";
        cin.clear();
        cin.ignore(10000,'\n');
    }
   switch(choice) // switch case for display options
    {
        case 1: // Inorder
            cout<<"CGPA (Inorder): "<<endl;
            Display_CGPA_Inorder(cgpaRoot);
            cout<<endl;
            cin.ignore(numeric_limits<streamsize>::max(),'\n'); // clear buffer
            break;
        case 2: // Preorder
            cout<<"CGPA (Preorder): "<<endl;
            Display_CGPA_Preorder(cgpaRoot);
            cout<<endl;
            cin.ignore(numeric_limits<streamsize>::max(),'\n'); // clear buffer
            break;
        case 3: // Postorder
            cout<<"CGPA (Postorder): "<<endl;
            Display_CGPA_Postorder(cgpaRoot);
            cout<<endl;
            cin.ignore(numeric_limits<streamsize>::max(),'\n'); // clear buffer
            break;
        default: // Invalid choice
            cout<<"Invalid choice! Please enter 1, 2, or 3"<<endl;
    }
}
Student_Management_System::TreeNode* 
Student_Management_System::Insert_CGPA(Student_Management_System::TreeNode* root, Student_Management_System::Student s) // This function inserts a node into AVL tree based on CGPA
{
    if(root==nullptr)  // base case: found null position
    {
        TreeNode* newNode=new TreeNode;
        newNode->data=s;
        newNode->left=newNode->right=nullptr;
        newNode->height=1;
        return newNode;
    }
    if(s.cgpa<root->data.cgpa) // traverse left
        root->left=Insert_CGPA(root->left,s);
    else if(s.cgpa>root->data.cgpa)
        root->right=Insert_CGPA(root->right,s);
    else 
    {
    // Duplicate CGPA found → decide where to put student
    // Use ID as secondary key
    if(s.id<root->data.id) // traverse left
        root->left=Insert_CGPA(root->left,s);
    else // traverse right
        root->right=Insert_CGPA(root->right,s);
}
    // Update height
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));
    // Balance factor
    int balance = getBalance(root);
    // Case 1: Left Left
    if(balance > 1 && s.cgpa < root->left->data.cgpa) // unbalanced left subtree
        return rightRotate(root);
    // Case 2: Right Right
    if(balance < -1 && s.cgpa > root->right->data.cgpa) // unbalanced right subtree
        return leftRotate(root);
    // Case 3: Left Right
    if(balance > 1 && s.cgpa > root->left->data.cgpa) // unbalanced left right subtree 
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
   // Case 4: Right Left
    if(balance < -1 && s.cgpa < root->right->data.cgpa)  // unbalanced right left subtree
    {
        root->right=rightRotate(root->right); // perform right rotation
        return leftRotate(root); // perform left rotation
    }
    return root; // unchanged
}
Student_Management_System::TreeNode* 
Student_Management_System::Delete_CGPA(Student_Management_System::TreeNode* root, float cgpa, int id)  // This function deletes a node from AVL tree based on CGPA and ID
{
    if(root==nullptr) // base case: not found
    return root;
    if(cgpa<root->data.cgpa)  // traverse left
    {
        root->left=Delete_CGPA(root->left,cgpa,id);
    }
    else if(cgpa>root->data.cgpa) // traverse right
     {
        root->right=Delete_CGPA(root->right,cgpa,id); // traverse right
    }
    else if(cgpa==root->data.cgpa)  // found matching CGPA
    {
        if(id==root->data.id) 
        {
            //  Normal delete logic
            if(root->left==nullptr||root->right==nullptr) // One child or no child
            {
                TreeNode* temp=root->left?root->left:root->right;
                if(temp==nullptr)
                {
                    temp=root;
                    root=nullptr;
                }
                else 
                {
                    *root=*temp; // copy contents
                }
                delete temp;
            }
            else
            {
                // Node with two children: get inorder successor
                TreeNode* temp=root->right;
                while(temp->left!=nullptr)
                temp=temp->left;
                root->data=temp->data;
                root->right=Delete_CGPA(root->right,temp->data.cgpa,temp->data.id); // delete inorder successor
            }
        }
        else if(id<root->data.id)  // traverse left
        {
            root->left=Delete_CGPA(root->left,cgpa,id); // traverse left
        }
        else
        {
            root->right=Delete_CGPA(root->right,cgpa,id); // traverse right
        }
    }
    if(root==nullptr)
    return root;
    // Update height
    root->height=1+max(getHeight(root->left),getHeight(root->right));
    // Balance factor
    int balance=getBalance(root);
    // Balance cases
    if(balance>1&&getBalance(root->left)>=0)
        return rightRotate(root);   // Left Left case
    if(balance>1&&getBalance(root->left)<0)
     {
        root->left=leftRotate(root->left);
        return rightRotate(root); // Left Right case
    }
    if(balance<-1&&getBalance(root->right)<=0)
        return leftRotate(root); // Right Right case
    if(balance<-1&&getBalance(root->right)>0) 
    {
        root->right=rightRotate(root->right);
        return leftRotate(root); // Right Left case
    }
    return root; // unchanged
}
void Student_Management_System::Display_CGPA_Inorder(TreeNode* root) // This function displays CGPA in inorder
{
    if(root==nullptr) // check if root is null
    {
        return;
    }
    Display_CGPA_Inorder(root->left);
    cout<<root->data.cgpa<<" ";
    Display_CGPA_Inorder(root->right);
}
void Student_Management_System::Display_CGPA_Preorder(TreeNode* root) // This function displays CGPA in preorder
{
    if(root==nullptr) // check if root is null
    {
        return;
    }
    cout<<root->data.cgpa<<" ";
    Display_CGPA_Preorder(root->left);
    Display_CGPA_Preorder(root->right);
}
void Student_Management_System::Display_CGPA_Postorder(TreeNode* root) // This function displays CGPA in postorder
{
    if(root==nullptr) // check if root is null
    {
        return;
    }
    Display_CGPA_Postorder(root->left);
    Display_CGPA_Postorder(root->right);
    cout<<root->data.cgpa<<" ";
}
//================================== Exit and Utility Functions ===================//
int Student_Management_System::getHeight(Student_Management_System::TreeNode* node)   // This function returns height of node
{
    return (node == nullptr) ? 0 : node->height;
}
int Student_Management_System::getBalance(TreeNode* node)  // This function calculates balance factor
{
    return (node == nullptr) ? 0 : getHeight(node->left) - getHeight(node->right);
}
Student_Management_System::TreeNode* 
Student_Management_System::rightRotate(Student_Management_System::TreeNode* y) // This function performs right rotation
 {
    TreeNode* x=y->left;
    TreeNode* T2=x->right;
    // Perform rotation
    x->right=y;
    y->left=T2;
    // Update heights
    y->height=max(getHeight(y->left),getHeight(y->right))+1;
    x->height=max(getHeight(x->left),getHeight(x->right))+1;
    return x; // new root
}
Student_Management_System::TreeNode* 
Student_Management_System::leftRotate(Student_Management_System::TreeNode* x)  // This function performs left rotation
{
    TreeNode* y=x->right;
    TreeNode* T2=y->left;
    // Perform rotation
    y->left=x;
    x->right=T2;
    // Update heights
    x->height=max(getHeight(x->left),getHeight(x->right))+1;
    y->height=max(getHeight(y->left),getHeight(y->right))+1;
    return y; // new root
}
void Student_Management_System::Exit_System() // This function exits the system
{
    cout << "\n+=================================================+\n";
    cout << "||                                                ||\n";
    cout << "||   Thank you for using Student Management System||\n";
    cout << "||   Exiting the system... Goodbye!               ||\n";
    cout << "||                                                ||\n";
    cout << "+=================================================+\n";
    delete[] studentArray;
    studentArray=nullptr;
    head=nullptr;
    stackTop=nullptr;
    front=nullptr;
    rear=nullptr;
    cgpaRoot=nullptr;
    exit(0);
}
void Student_Management_System::Clear_Screen()  // This function clears the console screen
{
    system("CLS");  // Windows command to clear the console
}
void Student_Management_System::List_Size() // This function shows the size of linked list
{
    int count=0;
    ListNode* temp=head;
    while(temp!=nullptr) // Here traverse the linked list
    {
        count++; // increment count
        temp=temp->next; // move to next
    }
    cout<<"\n+=================================+\n";
    cout<<"  Total Students in Linked List: "<<count<<endl;
    cout<<"+=================================+\n";
}
int main() // Main function
{
    Student_Management_System sms; // Create instance of Student Management System
    string input;
    int choice;
    sms.Login_System();
    while(true) // Main loop
    {
        sms.Show_Menu();  // Display menu
        getline(cin,input);
        bool valid=true;
        // Check if input is empty or too long
        if(input.empty()||input.length()>=5)
        {
            valid=false;
        }
        // Check if all characters are digits
        for(char c:input)
        {
            if(!isdigit(c)) // if not a digit
            {
                valid=false;
                break;
            }
        }
        if (!valid) // if input is invalid
        {
            cout<<"Invalid input Please enter a valid number (digits only, max 4 digits).\n\n";
            continue; // go back to menu
        }
        // Convert to integer after validation
        choice=stoi(input); 
        switch(choice)
        {
            case 1: sms.Add_Student();  // Here we call add student function
            break;
            case 2: sms.Delete_Student();  // Here we call delete student function
            break;
            case 3: sms.Search_Student();  // Here we call search student function
            break;
            case 4: sms.Display_Students(); // Here we call display all students function
            break;
            case 5: sms.Display_CGPA(); // Here we call display CGPA function
            break;
            case 6: sms.Register_Student_Add_to_System(); // Here we call register student function
            break;       // Queue
            case 7: sms.Undo_Last_Delete();  // Here we call undo last delete function
            break;       // Stack
            case 8: sms.Add_Fee_Details();  // Here we call add fee details function
            break;
            case 9: sms.Nominate_Student_Convocation2025(); // Here we call nominate student for convocation function
            break;
            case 10: sms.Display_Fee_Details();  // Here we call display fee details function
            break;
            case 11: sms.List_Size(); // Here we call show list size function
            break;
            case 12: sms.Clear_Screen();  // Here we call clear screen function
            break;
            case 13: sms.Exit_System(); // Here we call exit system function
            break;
            case 14: 
            cout << "Returning to menu..."<<endl;  //  Here we just re displays menu
            break;
            default: cout<< "Invalid choice. Please try again.\n"; // Here We Handle invalid menu choice
        }
        cout<<"\n"; // spacing between operations
    }
    return 0; // end of main
}