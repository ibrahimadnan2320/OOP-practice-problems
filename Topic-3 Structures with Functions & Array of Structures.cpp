//Define a structure named Book 
//with int id; and float price;. 
//Write a function named addBookPrices() that takes 
//an array of Book structures and its size, 
//calculates the total price of all books, and returns the total as a float.
//In main(), declare an aray of 3 Book structures, 
//assign values to their members, call addBookPrices(), 
//and print the returned total using cout

#include<iostream>
using namespace std;
struct book{
	int id;
	float price;
};
float addBookPrices(book arr[],int size)
	{
			float total=0;
			for(int i=0;i<size;i++)
			{
				total +=arr[i].price;
			}
			return total;
	}
int main()
{
	book b[3];
	b[0].price=10;
	b[1].price=20;
	b[2].price=30;

	cout<<addBookPrices(b,3);
}
