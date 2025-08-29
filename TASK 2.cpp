#include <iostream>
#include <fstream>
using namespace std;

class Book{
	public:
	int bookId;
	string author;
	string 	title;
	int quantity;
};
class Library{
	public:
	Book books[100];
	int count = 0;
	
	Library(){
		loadBooks();
	}
	void showMenu(){
		cout<<" ==== Welcome To Library ===="<<endl;
		cout<<" 1. Add Books.      "         <<endl;
		cout<<" 2. View All Books. "         <<endl;
		cout<<" 3. Borrow A Book.  "         <<endl;
		cout<<" 4. Return A Book.  "         <<endl;
		cout<<" 5.  Exit.          "         <<endl;
		cout<<" Choose Number Between (1/5):"<<endl;
	}
	//Function to add a New Book
	void addBooks(){
		cout<<" Enter Book ID:" <<endl;
		cin>>books[count].bookId;
		
		cout<<" Enter Book Title:" <<endl;
		cin.ignore();
		getline(cin,books[count].title);
		
		cout<<" Enter Author Name: " <<endl;
		cin>>books[count].author;
		
        cout<<" Enter Quantity: "  <<endl;
        cin>>books[count].quantity;
        
        count++;
        
        cout<<" Your Book is Added!!"<<endl;
        saveBooks();
        
	}
	
	//function to view all books
	void viewBooks(){
		if (count == 0){
			cout<<"No Books To show!!"<<endl;
		}
		cout<<"View All Books" <<endl;
		for (int i=0;i<5;i++){
			cout<< "   ID:  "     <<books[i].bookId;
			cout<< " | TITLE: "   <<books[i].title;
			cout<< " | AUTHOR: "  <<books[i].author;
			cout<< " | QUANTITY:" <<books[i].quantity;
			
		}
	}
	 
   //function to borrow a book
   void borrowBook(){
   	int id;
   	cout<<" Enter ID: " <<endl;
   	cin>>id;
   	
   	for(int i=0; i<count ; i++){
   		if(books[i].bookId==id){
   			if(books[i].quantity>0){
   				books[i].quantity--;
   				 cout << "Book borrowed!" << endl;
                    saveBooks();
                } else {
                    cout << "Not available!" << endl;
                }
                return;
            }
        }
        cout << "Book not found!" << endl;
			   }
		   
   
   //function to return a book
  void returnBook(){
  	int id;
        cout << "Enter Book ID to return: " <<endl;
        cin >> id;

        for (int i = 0; i < count; i++) {
            if (books[i].bookId == id) {
                books[i].quantity++;
                cout << "Book returned!" << endl;
                saveBooks();
                return;
            }
        }
        cout << "Book not found!" << endl;
    }
	
	
	// Save books to file
    void saveBooks() {
        ofstream file("books.txt");
        for (int i = 0; i < count; i++) {
            file << books[i].bookId << endl;
            file << books[i].title << endl;
            file << books[i].author << endl;
            file << books[i].quantity << endl;
        }
        file.close();
    }

    // Load books from file
    void loadBooks() {
        ifstream file("books.txt");
        if (!file) return; // If no file, just continue

        count = 0;
        while (file >> books[count].bookId) {
            file.ignore();
            getline(file, books[count].title);
            getline(file, books[count].author);
            file >> books[count].quantity;
            count++;
        }
        file.close();
    }
};

	
	

int main() {
    Library lib;
    int choice;

    

    while (true) {
        lib.showMenu();
        cin >> choice;

        if (choice == 1) lib.addBooks();
        else if (choice == 2) lib.viewBooks();
        else if (choice == 3) lib.borrowBook();
        else if (choice == 4) lib.returnBook();
        else if (choice == 5) break;
        else cout << "Invalid choice!" << endl;
    }

    cout << "Goodbye!" << endl;
    return 0;
}
