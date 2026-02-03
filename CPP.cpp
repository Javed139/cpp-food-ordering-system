#include <iostream>#include <iomanip>
#include <string>
#include <cstdlib>
using namespace std;
bool isValidEmail(const string &email) 
{
    size_t atSymbolPos = email.find("@");
    size_t dotComPos = email.find(".com");

    return (atSymbolPos != string::npos) && (dotComPos != string::npos) && (atSymbolPos < dotComPos);
}

void login(const string &Username, const string &Password) 
{
    string check_username, check_password;

    cout << "Enter your username: ";
    cin >> check_username;
    cout << "Enter your password: ";
    cin >> check_password;

    while (Username != check_username || Password != check_password) 
	{
        cout << endl << endl << "Incorrect username or password. Retry" << endl << endl;
        cout << "Enter your username: ";
        cin >> check_username;
        cout << "Enter your password: ";
        cin >> check_password;

        if (Username == check_username && Password == check_password) 
		{
            cout << endl << "Account successfully logged in" << endl << endl;
            break;
        }
    }
}
float calculate_Bill(int choice, char size, int quantity) 
{
    float price = 0;

    switch (choice) {
        case 1:
            price = (size == 'f') ? 250 * quantity : 150 * quantity;
            break;
        case 2:
            price = (size == 'f') ? 300 * quantity : 150 * quantity;
            break;
        case 3:
            price = (size == 'f') ? 220 * quantity : 120 * quantity;
            break;
        case 4:
            price = (size == 'f') ? 120 * quantity : 70 * quantity;
            break;
        case 5:
            price = 10 * quantity;
            break;
        default:
            cout << "Invalid choice!" << endl;
            return -1;
    }

    return price;
}
void calculate_Discount(float total_Price) 
{
    const float DISCOUNT_THRESHOLD_1 = 2000.0;
    const float DISCOUNT_THRESHOLD_2 = 4000.0;
    const float DISCOUNT_PERCENTAGE_1 = 0.05;
    const float DISCOUNT_PERCENTAGE_2 = 0.1;

    if (total_Price > DISCOUNT_THRESHOLD_2) 
	{
        total_Price -= (total_Price * DISCOUNT_PERCENTAGE_2);
        cout << "You have been given a discount of 10%! Your new total is Rs " << total_Price << endl;
    } 
	else if (total_Price > DISCOUNT_THRESHOLD_1) 
	{
        total_Price -= (total_Price * DISCOUNT_PERCENTAGE_1);
        cout << "You have been given a discount of 5%! Your new total is Rs " << total_Price << endl;
    }
}
void Payment_method(int method, int onlinepay) 
{
    int accno;
    cout << endl << "How would you like to pay?" << endl;
    cout << "Enter 1 for cash." << endl;
    cout << "Enter 2 for online payment." << endl;
    cin >> method;

    if (method == 1) 
	{
        cout << "Please pay at the counter. Thanks." << endl;
    }

    if (method == 2) 
	{
        cout << "Enter 1 for jazzcash." << endl << "Enter 2 for easypaisa" << endl;
        cin >> onlinepay;
        if (onlinepay == 1) 
		{
            cout << "Enter your jazzcash account number: ";
            cin >> accno;
            cout << "Your payment has been confirmed with your jazzcash account. Thanks!" << endl;
        }
        if (onlinepay == 2) 
		{
            cout << "Enter your easypaisa account number: ";
            cin >> accno;
            cout << "Your payment has been confirmed with your easypaisa account. Thanks!" << endl;
        }
    }
}

// Function for delivery or dine in
void sit(int choice, string hostel, string room) {
    cout << endl << "Please choose if you would like to get dine in/home-delivery." << endl
         << "Enter 1 for Dine in." << endl
         << "Enter 2 for Delivery.";
    cin >> choice;

    switch (choice) {
        case 1:
            cout << "Please pick up your meal from the counter :) " << endl;
            break;
        case 2:
            cout << "Please enter your Hostel number: ";
            cin >> hostel;
            cout << "Please enter your Room number: ";
            cin >> room;
            cout << "Address confirmed for hostel: " << hostel << " and room: " << room << endl
                 << " Your meal will be delivered to you within 30 minutes." << endl << "Thank you!";
            break;
        default:
            cout << "Invalid choice" << endl;
    }
}

int main() {
    int choice;
    string room, hostel;
    string username, password, email;
    int total_Items = 0, quantity, reg;
    char size;
    float total_Price = 0, item_Price = 0;
    int method = 0, onlinepay = 0;

    //using 2D arrays to display menu 
    string menu[6][3] = {
        {" Item", "Quantity", "Price"},
        {"1. Pulao", "Half/Full", "150 rs/250 rs"},
        {"2. Biryani", "Half/Full", "150 rs/300 rs"},
        {"3. Karahi", "Half/Full", "120 rs/220 rs"},
        {"4. Sabzi", "Half/Full", "70 rs/120 rs"},
        {"5. Roti", "      -      ", "10 rs"}
    };

    cout << endl << "*************************" << "Signup" << "**************************" << endl << endl;
    cout << "Create your account" << endl << endl;
    
    
    for (int attempt = 1; attempt <= 6; ++attempt) {
        cout << "Enter your email: ";
        cin >> email;

        if (isValidEmail(email)) {                  //calling function to check email is valid or not 
            cout << "Email is valid. Thank you!" << endl;
            break;
        } else {
            cout << "Invalid email address. Please enter a valid email containing '@' and ending with '.com'." << endl;
        }

        if (attempt == 3) {
            cout << "Maximum attempts reached. Exiting." << endl;
            exit(1);
        }
    }

    //taking input to create account 
    cout <<endl<<"Enter your username: ";
    cin >> username;
    cout << "Enter your password: ";
    cin >> password;
    cout << "Enter your reg no: ";
    cin >> reg;

    cout << endl;
    cout<<"Account successfully created!"<<endl;
    cout<<"******************************" << "login" << "*******************************" << endl << endl;
    login(username, password);

    cout << endl << "Displaying the lunch menu for today:" << endl << endl;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 3; j++) {
            cout << menu[i][j] << "\t";   //calling function to display menu 
        }
        cout << endl;
    }

    while (true) {
        cout << endl << "Please enter the item number (1-5) you'd like to order. Enter 0 to exit:  ";
        cin >> choice;
        if (choice == 0) {
            break;
        }

        if (choice != 5) {
            cout << "Enter the size (f for full and h for half):  ";
            cin >> size;
        }

        cout << "How much quantity do you want?:  ";
        cin >> quantity;

        float item_Price = calculate_Bill(choice, size, quantity); //calling function to calculate price and bill 

        if (item_Price == -1)
            continue;

        total_Items++;
        total_Price += item_Price;

        cout << endl << "Item added to the order. Your current bill is " << "  " << total_Price << " Rs" << endl;
    }
  
    //calling function for discount 
    if (total_Price > 2000) {
        calculate_Discount(total_Price);
    }

    // calling function for method 
    Payment_method(method, onlinepay);  

    //function call for delivery or dine in 
    sit(choice, hostel, room); 
    
    cout << endl << "Overall Order Summary:" << endl << "";
    cout << username << "     " << reg << endl;
    cout << "Total items ordered: " << total_Items << endl;
    cout << "Total bill: " << total_Price << " Rs" << endl;
    if (total_Price > 2000) {
        calculate_Discount(total_Price);
    }
    

    return 0;
}
    
