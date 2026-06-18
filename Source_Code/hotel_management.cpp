

#include<iostream>
#include<cstring>
#include<ctime>
#include<cstdlib>
#include<string>
#include<fstream>

using namespace std;

//Constants and Global Variables
int BookingNo = 100; //For generating BookingID
const int SIZE = 300;

//Enumerations for Bed and Payment Types
enum Beds {
	single = 3,
	queen = 2,
	king = 1
};
enum PaymentMethod {
	cash,
	visa,
	instapay
};

//Room Structure  (Describes a hotel room and its booking info)

struct Room {
	int RoomNo;     // Room Number (fixed unless deleted)

	int NoOfBeds;   // Number of beds in the room

	Beds BedType;   // Type of beds

	int BookingID;  // Unique booking ID (-1 if available)

	string StartDate; // Start date of stay

	string EndDate;   // End date of stay 

	double PricePerNight; // Room price per night

	string CustomerName; // Customer Name for BookingID

	bool CheckedIn;



};

//function prototypes

void BookRoom(Room rooms[], const int maxRooms, int& Roomcount);    // Book a room    (Done)
void DeleteRoom(Room rooms[], const int maxRooms, int& Roomcount);  // Delete a room   (done )
//void AddRoom(Room rooms[], const int maxRooms, int& Roomcount);     // Add a new room
void SavetoFile(Room rooms[], const int maxRooms, const string& filename);                                                  // Save room data to a file 
void CalculateBill(const Room rooms[], int const maxRooms);          // Calculate bill for a booked room (done)
int CalculateDaysStayed(string Start, string End);                  // Calculate total days stayed      (done)

//Date and String Validation

bool DateIsValid(string Date);                           // Validate date format (done)
bool IsNameValid(string name);                           // This function checks if the name contains only letters and spaces. (done)
bool EndDateValid(string Start, string End);             // Validate that end date is after start date (done)
bool IsDateWithinBooking(string Current, string Start, string End); // Return true if currentDate >= startDate and currentDate <= endDate


// Check-in/out processes

void CheckIn(Room rooms[], const int maxRooms);              // Process check-in for a booking
void CheckOut(Room rooms[], const int maxRooms);             // Process check-out for a booking


int main()

{
	ofstream file("Hotelmanegment.csv");
	Room rooms[SIZE];
	int RoomCount = 300;//Keeps track of how many rooms have been added
	string CurrentDate;

	// Room Initialization (assign types and prices)

	for (int i = 0; i < 100; i++) {
		rooms[i].RoomNo = i + 1;
		rooms[i].NoOfBeds = 3;
		rooms[i].BedType = single;
		rooms[i].BookingID = -1;
		rooms[i].PricePerNight = 400.0;
	}


	for (int i = 100; i < 200; i++) {
		rooms[i].RoomNo = i + 1;
		rooms[i].NoOfBeds = 2;
		rooms[i].BedType = queen;
		rooms[i].BookingID = -1;
		rooms[i].PricePerNight = 500.0;
	}

	for (int i = 200; i < 300; i++) {
		rooms[i].RoomNo = i + 1;
		rooms[i].NoOfBeds = 1;
		rooms[i].BedType = king;
		rooms[i].BookingID = -1;
		rooms[i].PricePerNight = 600.0;
	}





	//Ask for current date 
	/*cout << "Please enter the current date in the following format:" << endl << "dd/mm/yyyy:  ";
	cin >> CurrentDate;
	while (!DateIsValid(CurrentDate)) {
		cout << "Invalid Date Format! Please try again : ";
		cin >> CurrentDate;
	}*/

	//Initialize all rooms to "not booked" using sentinel -1
	for (int i = 0; i < SIZE; i++) {
		rooms[i].BookingID = -1;
	}


	int choice;
	do {
		//show main menu
		cout << "\nWelcome to Hotel Management System!" << endl;
		cout << "Please select an option: " << endl;
		cout << "1 : Book Room" << endl;
		cout << "2 : Add Room" << endl;
		cout << "3 : Delete Room" << endl;
		cout << "4 : Save Inventory to File" << endl;
		cout << "5 : Check in" << endl;
		cout << "6 : Check out" << endl;
		cout << "7 : Calculate Bill" << endl;
		cout << "8 : Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;


		switch (choice) {
		case 1:
			BookRoom(rooms, SIZE, RoomCount);
			break;
			//case 2:
				//AddRoom(rooms, SIZE, RoomCount);
				//break;
		case 3:
			DeleteRoom(rooms, SIZE, RoomCount);
			break;
		case 4:
			SavetoFile(rooms, SIZE, "Hotelmanegment.csv");
			break;
		case 5:
			CheckIn(rooms, SIZE);
			break;
		case 6:
			CheckOut(rooms, SIZE);
			break;
		case 7:
			CalculateBill(rooms, SIZE);
			break;
		default:
			cout << "Invalid Choice! Please try again: ";
		}
	} while (choice != 8);
}

// Date and String Validations

bool DateIsValid(string Date) {
	if (Date.length() != 10 || Date[2] != '/' || Date[5] != '/') return false;

	string day1 = Date.substr(0, 2);
	string month1 = Date.substr(3, 2);
	string year1 = Date.substr(6, 4);

	int day = stoi(day1);
	int month = stoi(month1);
	int year = stoi(year1);

	if (day < 1 || day > 31) return false;
	if (month < 1 || month > 12) return false;
	if (year != 2025) return false;

	return true;
}

bool EndDateValid(string Start, string End) {
	// Extract day, month, year from Start
	int startday = stoi(Start.substr(0, 2));
	int startmonth = stoi(Start.substr(3, 2));
	int startyear = stoi(Start.substr(6, 4));

	// Extract day, month, year from End
	int endday = stoi(End.substr(0, 2));
	int endmonth = stoi(End.substr(3, 2));
	int endyear = stoi(End.substr(6, 4));


	if (endyear < startyear) return false;
	if (endyear == startyear && endmonth < startmonth) return false;
	if (endyear == startyear && endmonth == startmonth && endday <= startday) return false;
	return true;

}


bool IsNameValid(string name) {
	// Name should not be empty
	if (name == " ") {
		return false;
	}
	for (int i = 0; i < name.length(); i++) {
		// Check if each character is a letter or a space
		if (!isalpha(name[i]) && name[i] != ' ') {
			return false;
		}
	}
	return true;

}




int CalculateDaysStayed(string Start, string End) {
	// Extract day, month, year from Start
	int startday = stoi(Start.substr(0, 2));
	int startmonth = stoi(Start.substr(3, 2));
	int startyear = stoi(Start.substr(6, 4));

	// Extract day, month, year from End
	int endday = stoi(End.substr(0, 2));
	int endmonth = stoi(End.substr(3, 2));
	int endyear = stoi(End.substr(6, 4));

	// Approximate day calculation: year * 365 + month * 30 + day
	int startTotal = (startyear * 365) + (startmonth * 30) + startday;
	int endTotal = (endyear * 365) + (endyear * 30) + endday;

	int total = (endTotal - startTotal);
	return total;


}

bool IsDateWithinBooking(string Current, string Start, string End) {
	// Extract day, month, year from Start
	int startday = stoi(Start.substr(0, 2));
	int startmonth = stoi(Start.substr(3, 2));
	int startyear = stoi(Start.substr(6, 4));

	// Extract day, month, year from End
	int endday = stoi(End.substr(0, 2));
	int endmonth = stoi(End.substr(3, 2));
	int endyear = stoi(End.substr(6, 4));

	// Extract day, month, year from End
	int currentday = stoi(Current.substr(0, 2));
	int currentmonth = stoi(Current.substr(3, 2));
	int currentyear = stoi(Current.substr(6, 4));

	if (currentyear<startyear || currentyear>endyear) {
		return false;
	}

	if (currentyear == startyear) {
		if (currentmonth < startmonth) return false;
		if (currentmonth == startmonth && currentday > startday)return false;
	}

	if (currentyear == endyear) {
		if (currentmonth > endmonth) return false;
		if (currentmonth == startmonth && currentday < endday)return false;
	}
	return true;
}



void BookRoom(Room rooms[], const int maxRooms, int& count) {

	if (count >= maxRooms)
	{
		cout << "All rooms are booked!!";
		return;
	}




	int BedChoice;
	string start, end;
	bool validDate = 1;




	int limitTot = 3;
	bool ReachedLimit = 0;
	int confirm;
	string name;


	// Let user choose bed type

	cout << "Please Enter type of bed" << endl << "";
	cout << "1. 3 Single Beds\n2. 2 Queen Beds\n3. 1 King Bed\n";
	cin >> BedChoice;

	Beds bedtype;
	int bedNo;


	switch (BedChoice) {

	case 1:
		bedtype = single;
		bedNo = 3;
		break;
	case 2:
		bedtype = queen;
		bedNo = 2;
		break;
	case 3:
		bedtype = king;
		bedNo = 1;
		break;

	default:
		cout << "Invalid choice!";
		return;
	}


	// Input and validate dates
	do {
		cout << "Please Enter start stay date(Format: DD/MM/YYYY): " << endl;
		cin >> start;

		if (!DateIsValid(start)) {
			cout << "Invalid format!" << endl;
			validDate = 0;

		}
		else {
			validDate = 1;
		}

	} while (validDate == 0);


	do {
		cout << "Please Enter end date(Format: DD/MM/YYYY): " << endl;
		cin >> end;

		if (!DateIsValid(end) && !EndDateValid(start, end)) {
			cout << "Invalid format!" << endl;
			validDate = 0;

		}
		else {
			validDate = 1;
		}

	} while (!validDate);

	// Find available room that matches bed type
	int roomIndex = -1;
	for (int i = 0; i < maxRooms; i++) {
		if ((rooms[i].BookingID == -1) && (rooms[i].BedType == bedtype) && (rooms[i].NoOfBeds == bedNo)) {
			roomIndex = i;
			break;
		}
	}

	if (roomIndex == -1) {
		cout << "No available rooms with selected bed type.\n";
		return;
	}

	// Ask for the user's name and validate it
	do {
		cout << "Enter your name: ";
		cin.ignore();
		getline(cin, name);

		if (!IsNameValid(name)) {
			cout << "Invalid name! Please only use letters and spaces." << endl;
		}

	} while (!IsNameValid(name));


	// Confirm booking
	cout << "Available room found: " << endl << "Room number: " << rooms[roomIndex].RoomNo << endl;;
	cout << "From" << start << " To: " << end << endl;
	cout << "Confirm booking? (1 for Yes / 2 for No): " << endl;
	cin >> confirm;

	if (confirm == 1) {
		cout << "Room Booked Successfully!" << endl;
		rooms[roomIndex].EndDate = end;
		rooms[roomIndex].StartDate = start;
		rooms[roomIndex].CustomerName = name;

		//Generating BookinID
		int nameTotal = 0;
		for (int i = 0; i <= name.length(); i++) {
			nameTotal += (int)name[i];
		}

		rooms[roomIndex].BookingID = nameTotal + (rooms[roomIndex].RoomNo * 10);
	}

	else {
		cout << "Room deleted successfully " << endl;
	}
	SavetoFile(rooms, maxRooms, "HotelManagement.csv");
}

void DeleteRoom(Room rooms[], const int maxRooms, int& Roomcount) {
	int RoomNum;
	string name;
	bool found = false;


	// Ask user to enter the room number for cancellation
	cout << "Please enter room number";
	cin >> RoomNum;

	// Ask for the user's name and validate it
	do {
		cout << "Enter your name: ";
		cin.ignore();
		getline(cin, name);

		if (!IsNameValid(name)) {
			cout << "Invalid name! Please only use letters and spaces." << endl;
		}

	} while (!IsNameValid(name));

	// Loop through all rooms to find the matching room number and customer name
	for (int i = 0; i < maxRooms; i++) {
		if (RoomNum == rooms[i].RoomNo && name == rooms[i].CustomerName) {
			if (rooms[i].BookingID != -1) {
				rooms[i].EndDate = "";
				rooms[i].StartDate = "";
				rooms[i].CustomerName = "";
				rooms[i].BookingID = -1;
				cout << "Booking for Room Number: " << RoomNum << " has been cancelled! " << endl;

			}
			else {
				cout << "Room Number: " << RoomNum << " is not booked yet!" << endl;
				break;
			}
			found = true;
		}
	}

	if (!found) {
		cout << "Room number " << RoomNum << " was not found in the hotel." << endl;
	}

	SavetoFile(rooms, maxRooms, "HotelManagement.csv");


}

void SavetoFile(Room rooms[], const int maxRooms, const string& filename) {
	ofstream outfile(filename);

	if (!outfile) {
		cout << "File not found";
	}

	for (int i = 0; i < maxRooms; i++) {
		outfile << rooms[i].BedType << ","
			<< rooms[i].BookingID << ","
			<< rooms[i].CheckedIn << ","
			<< rooms[i].CustomerName << ","
			<< rooms[i].EndDate << ","
			<< rooms[i].NoOfBeds << ","
			<< rooms[i].PricePerNight << ","
			<< rooms[i].RoomNo << ","
			<< rooms[i].StartDate << endl;

	}
	outfile.close();
	cout << "Rooms saved to file successfully." << endl;
}


void CalculateBill(const Room rooms[], int const maxRooms) {

	string name;
	double Total = 0;
	bool found = false;

	// Ask for the user's name and validate it
	do {
		cout << "Enter your name: ";
		cin.ignore();
		getline(cin, name);

		if (!IsNameValid(name)) {
			cout << "Invalid name! Please only use letters and spaces." << endl;
		}

	} while (!IsNameValid(name));

	// Loop through all rooms to find bookings under this name
	for (int i = 0; i <= maxRooms; i++)
	{
		if (name == rooms[i].CustomerName && (rooms[i].BookingID != -1)) {
			int days = ((CalculateDaysStayed(rooms[i].StartDate, rooms[i].EndDate)));
			double cost = days * (rooms[i].PricePerNight);

			Total += cost;
			found = true;

			cout << "Room " << rooms[i].RoomNo << ": " << days
				<< " nights x $" << rooms[i].PricePerNight
				<< " = $" << cost << endl;
		}


	}

	// Show total or error message
	if (!found)
	{
		cout << "No bookingd found under this name " << endl;
	}
	else {
		cout << "Your total is $: " << Total;
	}


}

void CheckIn(Room rooms[], const int maxRooms) {
	string name;
	string date;
	int RoomNum;

	// Ask for the user's name and validate it
	do {
		cout << "Enter your name: ";
		cin.ignore();
		getline(cin, name);

		if (!IsNameValid(name)) {
			cout << "Invalid name! Please only use letters and spaces." << endl;
		}

	} while (!IsNameValid(name));

	//Ask for the current date

	cout << "Enter current date: ";
	cin >> date;

	cout << "Rooms booked under this name: " << endl;
	bool found = false;
	for (int i = 0; i < maxRooms; i++) {
		if (rooms[i].CustomerName == name && (IsDateWithinBooking(date, rooms[i].StartDate, rooms[i].EndDate) == true)) {
			cout << "Room Number: " << rooms[i].RoomNo << endl;
			found = true;

		}
	}
	if (!found) {
		cout << "No rooms booked under this name ";
		return;
	}

	//Allow the user to check into multiple rooms

	cout << "Enter the Room Numbers you would like to check in(enter 0 to stop)" << endl;;

	do {
		cout << "Room Number: ";
		cin >> RoomNum;

		if (RoomNum == 0) {
			break;

		}
		bool roomfound = false;

		//Verify that the room number belongs to the user and is valid for check - in

		for (int i = 0; i < maxRooms; i++) {
			if (rooms[i].RoomNo == RoomNum && rooms[i].CustomerName == name) {
				rooms[i].CheckedIn = true;
				cout << "You have successfully checked in to room " << RoomNum << endl;
				roomfound = true;
				break;
			}
		}
		if (!roomfound) {
			cout << "Room " << RoomNum << " not found or not booked under your name" << endl;
		}


	} while (RoomNum != 0);
	SavetoFile(rooms, maxRooms, "HotelManagement.csv");

}

void CheckOut(Room rooms[], const int maxRooms) {
	string name;
	string date;
	int RoomNum;

	// Ask for the user's name and validate it
	do {
		cout << "Enter your name: ";
		cin.ignore();
		getline(cin, name);

		if (!IsNameValid(name)) {
			cout << "Invalid name! Please only use letters and spaces." << endl;
		}

	} while (!IsNameValid(name));

	//Ask for the current date

	cout << "Enter current date: ";
	cin >> date;

	cout << "Rooms Checked in under this name: " << endl;
	bool found = false;
	for (int i = 0; i < maxRooms; i++) {
		if (rooms[i].CustomerName == name && (rooms[i].CheckedIn)) {
			cout << "Room Number: " << rooms[i].RoomNo << endl;
			found = true;

		}
	}
	if (!found) {
		cout << "No rooms checked in under this name ";
		return;
	}

	//Allow the user to check out of multiple rooms

	cout << "Enter the Room Numbers you would like to check out (enter 0 to stop)" << endl;

	do {
		cout << "Room Number: ";
		cin >> RoomNum;

		if (RoomNum == 0) {
			break;

		}
		bool roomfound = false;

		//Verify that the room number belongs to the user and is valid for check - out

		for (int i = 0; i < maxRooms; i++) {
			if (rooms[i].RoomNo == RoomNum && rooms[i].CustomerName == name && (rooms[i].CheckedIn)) {

				rooms[i].CheckedIn = false;
				rooms[i].BookingID = -1;
				rooms[i].CustomerName = "";
				rooms[i].StartDate = "";
				rooms[i].EndDate = "";

				cout << "You have successfully checked out of room " << RoomNum << endl;
				roomfound = true;
				break;
			}
		}
		if (!roomfound) {
			cout << "Room " << RoomNum << " not found or not checked in under your name" << endl;
		}


	} while (RoomNum != 0);

	SavetoFile(rooms, maxRooms, "HotelManagement.csv");

}