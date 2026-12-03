//Define a structure named Rectangle with two integer members: 
//length and width. 
//Write a main() function that declares one Rectangle variable, 
//assigns values to its members, prints both values, 

#include<iostream>
using namespace std;
struct Rectangle
{
	float length;
	float width;
};
int main()
{
	Rectangle r1;
	r1.length = 20.026;
	r1.width = 98765.9876;
	
	cout<<"Length : "<<r1.length;
	cout<<"\nWidth : "<<r1.width;	
}
