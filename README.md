# Purpose
I built this class for several reasons :
- To help me build projects faster in C++.
- To practice OOP.
- To have fun :)

# How to Use
You make an object and give it the data, then generator what you want.  
You will find the result in a file you specify.  

Examples :   
You can generate the variable declarations/definitions
```cpp
vector<clsCodeGenerator::clsVariable> variables;
variables.push_back(clsCodeGenerator::clsVariable("string", "FirstName"));
variables.push_back(clsCodeGenerator::clsVariable("string", "LastName"));
variables.push_back(clsCodeGenerator::clsVariable("string", "Phone"));
variables.push_back(clsCodeGenerator::clsVariable("string", "Email"));
variables.push_back(clsCodeGenerator::clsVariable("int", "ID"));
variables.push_back(clsCodeGenerator::clsVariable("float", "Age"));

clsCodeGenerator my_generator("test.txt", "clsPerson", variables);
// clsCodeGenerator::OutMode to write from scartch
// clsCodeGenerator::AppendMode to append to the file
my_generator.GenerateVariables(clsCodeGenerator::OutMode);
```
File content :   
```cpp
string FirstName;
string LastName;
string Phone;
string Email;
int ID;
float Age;
```

You can generate the constructor
```cpp
my_generator.GenerateConstructor(clsCodeGenerator::OutMode);
```
File content : 
```cpp
clsPerson(string FirstName, string LastName, string Phone, string Email, int ID, float Age) {
	this->FirstName = FirstName;
	this->LastName = LastName;
	this->Phone = Phone;
	this->Email = Email;
	this->ID = ID;
	this->Age = Age;
}
```

You can generate getters
```cpp
my_generator.GenerateGetters(clsCodeGenerator::OutMode);
```
File content : 
```cpp
string GetFirstName() { return FirstName; }
string GetLastName() { return LastName; }
string GetPhone() { return Phone; }
string GetEmail() { return Email; }
int GetID() { return ID; }
float GetAge() { return Age; }
```

You can generate setters
```cpp
my_generator.GenerateSetters(clsCodeGenerator::OutMode);
```
File content : 
```cpp
void SetFirstName(string FirstName) { this->FirstName = FirstName; }
void SetLastName(string LastName) { this->LastName = LastName; }
void SetPhone(string Phone) { this->Phone = Phone; }
void SetEmail(string Email) { this->Email = Email; }
void SetID(int ID) { this->ID = ID; }
void SetAge(float Age) { this->Age = Age; }
```

You can generate properties
```cpp
my_generator.GenerateProperties(clsCodeGenerator::OutMode);
```
File content : 
```cpp
__declspec(property(get = GetFirstName, put = SetFirstName)) string FirstName;
__declspec(property(get = GetLastName, put = SetLastName)) string LastName;
__declspec(property(get = GetPhone, put = SetPhone)) string Phone;
__declspec(property(get = GetEmail, put = SetEmail)) string Email;
__declspec(property(get = GetID, put = SetID)) int ID;
__declspec(property(get = GetAge, put = SetAge)) float Age;
```

You can generate the whole class
```cpp
my_generator.GenerateClass();
```
File content : 
```cpp
class clsPerson
{ 
private:
	string FirstName;
	string LastName;
	string Phone;
	string Email;
	int ID;
	float Age;

public: 
clsPerson(string FirstName, string LastName, string Phone, string Email, int ID, float Age) {
	this->FirstName = FirstName;
	this->LastName = LastName;
	this->Phone = Phone;
	this->Email = Email;
	this->ID = ID;
	this->Age = Age;
}
	string GetFirstName() { return FirstName; }
	void SetFirstName(string FirstName) { this->FirstName = FirstName; }
	__declspec(property(get = GetFirstName, put = SetFirstName)) string FirstName;

	string GetLastName() { return LastName; }
	void SetLastName(string LastName) { this->LastName = LastName; }
	__declspec(property(get = GetLastName, put = SetLastName)) string LastName;

	string GetPhone() { return Phone; }
	void SetPhone(string Phone) { this->Phone = Phone; }
	__declspec(property(get = GetPhone, put = SetPhone)) string Phone;

	string GetEmail() { return Email; }
	void SetEmail(string Email) { this->Email = Email; }
	__declspec(property(get = GetEmail, put = SetEmail)) string Email;

	int GetID() { return ID; }
	void SetID(int ID) { this->ID = ID; }
	__declspec(property(get = GetID, put = SetID)) int ID;

	float GetAge() { return Age; }
	void SetAge(float Age) { this->Age = Age; }
	__declspec(property(get = GetAge, put = SetAge)) float Age;
};
```