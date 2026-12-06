//Topic 1: Classes and Objects
//
//Problem 1 (Easy): Create a Student class with private name (string) 
//and marks (int), a public setData(string n, int m) method, 
//and a show() method. In main(), create 1 Student object, set values, and print them.


#include<iostream>
using namespace std;
class student{
	private:
		string name;
		int marks;
	public:
	void setData(string n, int m)
	{
		name = n;
		marks = m;
	}	
	
	void show()	
	{
		cout<<"Name : "<<name;
		cout<<"\nMarks : "<<marks;
	}
};

int main()
{
	student s1;
	s1.setData("Ibrahim",24);
	s1.show();
}





