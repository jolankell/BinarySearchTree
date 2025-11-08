////
// Description: This class stores information on a computer scientist including their
// first and last name, their specialty in computer science, and their
// ID number. Their are some functions for this class to be used, and the
// class is also used in the BinarySearchTree class during the program.
////

#ifndef COMPUTERSCIENTIST_H
#define COMPUTERSCIENTIST_H

#include <string>

using namespace std;

class ComputerScientist {

  public:	
	ComputerScientist(const ComputerScientist& rhs);
	ComputerScientist();
	ComputerScientist(string firstName, string lastName, string speciality, int id);
	~ComputerScientist();

	string getFirstName() const;
	string getLastName() const;
	string getSpeciality() const;
	int getID() const;

	friend ostream& operator << (ostream &out,const ComputerScientist &computerScientist);
	bool operator == (const  ComputerScientist& rhs) const;
	bool operator < (const ComputerScientist& rhs) const;
	ComputerScientist & operator = (const  ComputerScientist& rhs);
	
  private:
	string firstName;
	string lastName;
	string speciality;
	int id;

};	// end of ComputerScientist class

#endif 

