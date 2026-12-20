#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define Max_Flights 100
#define Max_passengers 500
#define Max_booking 1000 
#define Max_payments 1000 
struct Flight{
	int flight_id;
	char airline[60];
	char flight_num[20];
	char departure[40];
	char arrival[40];
	char date[15];
	char time[15];
	float price;
	int totalseats;
	int available_seats;	
};
struct Passenger{
	int passenger_id;
	char passenger_name[40];
	int passenger_age;
	char passenger_gender;
	char phone[20];
	char email[60];
};
struct Booking{
	int booking_id;
	int passenger_id;
	int flight_id;
	int numberofseats;
	float total_fare;
	char booking_status[25];
};
struct Payment{
	int payment_id;
	int booking_id;
	float amount;
	char paymentcard[20];
	char payment_status;
};
struct Flight *flights = 0;
struct Passenger *passengers = NULL;
struct Booking *bookings = NULL;
struct Payment *payments = NULL;

int flightcount = 0;
int passengercount = 0;
int bookingcount = 0;
int paymentcount = 0;

// function decleration below:
void displayMainMenu(); // Main menu function decleared
// Admin menu decleration
int adminlogin();
void adminMenu();
// flight functions decleration
void addFlight();
void displayFlights();
void searchFlight();
void updateFlight();
void deleteFlight();
// passenger functions decleration
void registerpassenger();
void displaypassengers();
void searchpassengers();
void updatepassengers();
void deletepassengers();
// booking functions decleration
void bookflight();
void displaybookings();
void cancelbooking();
void generateTicket();
// payment functions decleration
void processpayment();
void generateReceipt();
void displayPayments();
// report generation function
void generateReports();
// all file handling functions decleration below
void loadflights();
void saveflights();
void loadpassengers();
void savepassengers();
void loadbookings();
void savebookings();
void loadpayments();
void savepayments();

int main(){
	loadflights();
	loadpassengers();
	loadbookings();
	loadpayments();
	displayMainMenu();
	return 0;
}

void displayMainMenu(){
	int choice;
	do{
		printf("\n==========================================\n");
		printf("FLIGHT BOOKING AND AIRLINE MANAGEMENT SYSTEM");
		printf("\n==========================================\n");
		printf("1. ADMIN LOGIN\n");
		printf("2. PASSENGER REGISTRATION\n");
		printf("3. SEARCH FLIGHTS\n");
		printf("4. BOOK FLIGHT\n");
		printf("5. CANCEL BOOKING\n");
		printf("6. GENERATE REPORTS\n");
		printf("7. VIEW AVALAIBLE FLIGHTS\n");
		printf("8. EXIT SYSTEM\n");
		printf("Enter your choice: ");
		if(scanf("%d",&choice)!=1){
			while(getchar() !='\n');
			printf("Invalid input ! please enter a number\n");
			choice =0;
			continue;
		}
		switch(choice){
			case 1:
				adminlogin();
				break;
			case 2:
				registerpassenger();
				break;
			case 3:
				searchFlight();
				break;
			case 4:
				bookflight();
				break;
			case 5:
				cancelbooking();
				break;
			case 6:
				generateReports();
				break;
			case 7:
				displayFlights();
				break;
			case 8:
				printf("SYSTEM EXITED SUCCESSFULLY ! THANK YOU FOR USING OUR SYSTEM !");
				break;
				
				default:
					printf("You have selected an Invalid choice Try again!");
		}
	} while(choice!=8);
}

	// breaking menu here
	int adminlogin(){
		char user_name[50];
		char password[30];
		printf("\n================ ADMIN LOGIN ==========================\n");
		printf("Enter Username: ");
		scanf("%49s", user_name);
		printf("Enter Password: ");
		scanf("%29s", password);
		if(strcmp(user_name, "administrator") == 0 && strcmp(password, "1214")== 0){
			printf("\nLogin Successful , Welcome Admin\n");
			adminMenu();
		    return 1;
		}
		else{
			printf("\nInvalid Username or Password !\n");
			return 0;
		}
	}
	void adminMenu(){
		int choice, ch;
		do{
			printf("\n********** ADMIN DASHBOARD **************\n");
			printf("1. ADD NEW FLIGHT\n");
			printf("2. SEARCH FLIGHT\n");
			printf("3. UPDATE FLIGHT\n");
			printf("4. DELETE FLIGHT\n");
			printf("5. VIEW ALL PASSENGERS\n");
			printf("6. VIEW ALL BOOKINGS\n");
			printf("7. VIEW PAYMENT RECORDS\n");
			printf("8. SEARCH PASSENGERS\n");
			printf("9. UPDATE PASSENGERS\n");
			printf("10.DELETE PASSENGERS\n");
			printf("11. VIEW REVENUE REPORT\n");
			printf("12. LOGOUT\n");
			printf("Select any one option from above to proceed: ");
			if(scanf("%d", &choice)!=1){
				while((ch=getchar())!='\n' && ch!=EOF);
				choice=0;
				printf("\nInvalid input please enter a number\n");
				continue;
			}
			switch(choice){
				case 1:
					addFlight();
					break;
				case 2:
					searchFlight();
					break;
				case 3:
					updateFlight();
					break;
				case 4:
					deleteFlight();
					break;
				case 5:
					displaypassengers();
					break;
				case 6:
					displaybookings();
					break;
				case 7:
					displayPayments();
					break;
				case 8:
					searchpassengers();
					break;
				case 9:
				    updatepassengers();
					break;
				case 10:
				    deletepassengers();
					break;
				case 11:
					generateReports();
					break;
				case 12:
					printf("\nADMIN LOGGED OUT SUCCESSFULLY !\n");
					break;
					
					default:
						printf("\nInvalid Choice ! Enter a number between(1-12)\n");
			}
		} while(choice!=12);
	} 
	
	void addFlight(){
		if(flightcount>=Max_Flights){
			printf("\n Flight limit reached !");
			return;
		}
		struct Flight * temp;
		temp = realloc(flights,(flightcount + 1) * sizeof(struct Flight));
		if(temp==NULL){
			printf("\nMemory Allocation Failed\n");
			return ;
		}
		flights =  temp;
		int nextID = 1001;
		int i;
		for(i=0; i<flightcount; i++){
			if(flights[i].flight_id>=nextID){
				nextID = flights[i].flight_id+1;
			}
		}
		flights[flightcount].flight_id = nextID;
		printf("\n========== ADD NEW FLIGHT ============\n");
		printf("FLIGHT ID: %d\n", flights[flightcount].flight_id);
		printf("Enter Airline Name: ");
		scanf(" %59[^\n]", flights[flightcount].airline);
		printf("Enter Flight Number: ");
		scanf(" %19[^\n]", flights[flightcount].flight_num);
		printf("Enter Departure City: ");
		scanf(" %39[^\n]", flights[flightcount].departure);
		printf("Enter Arrival City: ");
		scanf(" %39[^\n]", flights[flightcount].arrival);
		printf("Enter Flight Date: ");
		scanf(" %14[^\n]", flights[flightcount].date);
		printf("Enter Flight Time: ");
		scanf(" %14[^\n]", flights[flightcount].time);
		printf("Enter Ticket Price: ");
		if(scanf(" %f", &flights[flightcount].price)!=1 || flights[flightcount].price<=0){
			printf("\nInvalid Ticket Price\n");
			return;
		}
		printf("Enter Total Seats: ");
		if(scanf(" %d", &flights[flightcount].totalseats)!=1 || flights[flightcount].totalseats<=0){
			printf("\nInvalid Number Of Seats\n");
			return;
		}
		flights[flightcount].available_seats = flights[flightcount].totalseats;
		flightcount++;
		saveflights();
		printf("\nFLIGHT ADDED SUCCESSFULLY !\n");
	}
	void displayFlights(){
		int x;
		if(flightcount==0){
			printf("\nNo Available Flights\n");
			return;
		}
		printf("\n============= AVAILABLE FLIGHTS ==============\n");
		printf("%-8s %-20s %-12s %-15s %-15s %-12s %-10s %-10s\n","id", "airline", "Flight No", "From","To", "DATE", "PRICE", "SEATS");
		printf("------------------------------------------------------------------------------------------------------------------\n");
		for(x=0; x<flightcount;x++){
			printf("%-8d %-20s %-12s %-15s %-15s %-12s %-12.2f %-10d\n", flights[x].flight_id, flights[x].airline, flights[x].flight_num, flights[x].departure, flights[x].arrival, flights[x].date, flights[x].price,flights[x].available_seats);
		}
		printf("\n=================================================================================================================================\n");
	}
	void searchFlight(){
		int choice , i , found=0;
		int id;
		char flightNo[20];
		char departure[40] , destination[40] , date[15];
		if(flightcount==0){
			printf("\n No Flights Available");
			return;
		}
		printf("\n=========== SEARCH FLIGHTS =============\n");
		printf("1. Search by Flight ID\n");
		printf("2. Search by Flight Number\n");
		printf("3. Search by  Route\n");
		printf("4. Search by Date\n");
		printf("Enter your choice: ");
		if(scanf("%d",&choice)!=1){
			while((i=getchar())!='\n' && i!=EOF);
			printf("\nInvalid input please enter a number\n");
			return;
		}
		switch(choice){
			case 1:
				printf("Enter Flight ID: ");
				scanf("%d", &id);
				break;
			case 2:
				printf("Enter Flight Number: ");
				scanf("%19s", flightNo);
				break;
			case 3:
				printf("Enter Departure City: ");
				scanf(" %39[^\n]", departure);
				printf("Enter Destination City: ");
				scanf(" %39[^\n]", destination);
				break;
			case 4:
				printf("Enter Flight Date (DD/MM/YY): ");
				scanf("%14s", date);
				break;
				default:
					printf("\nInvalid Search Choice\n");
					return;
		}
		for(i=0 ; i<flightcount; i++){
			if(choice==1 && flights[i].flight_id==id) {
				found = 1;
			}
		
		else if(choice==2 && strcmp(flights[i].flight_num, flightNo)==0){
		        found = 1;	
		}
		else if(choice==3 && strcmp(flights[i].departure , departure)==0 && strcmp(flights[i].arrival,destination)==0){
			found = 1;
		}
		else if(choice==4 && strcmp(flights[i].date,date)==0){
		found = 1;	
		}
		if(found==1){
			printf("\n========== FLIGHT FOUND ============\n");
			printf("FLIGHT ID: %d\n",flights[i].flight_id);
			printf("AIRLINE: %s\n",flights[i].airline);
			printf("FLIGHT NUMBER: %s\n",flights[i].flight_num);
			printf("DEPARTURE: %s\n",flights[i].departure);
			printf("ARRIVAL: %s\n",flights[i].arrival);
			printf("DATE: %s\n",flights[i].date);
			printf("TIME: %s\n",flights[i].time);
			printf("TICKET PRICE: Rs %.2f\n",flights[i].price);
			printf("AVAILABLE SEATS: %d\n",flights[i].available_seats);
			break;
		}
	}
		if(found==0){
			printf("\nFLIGHT NOT FOUND !\n");
		}
	}
void updateFlight()
{
		int id, i, choice, found = -1, booked, seats, ch;
		float price;
		if(flightcount==0)
		{
			printf("\nNo Flights Avaialble \n");
			return;
		}
		printf("\n========UPDATE FLIGHT========\n");
		printf("Enter Flight ID to update: ");
		if(scanf("%d", &id) != 1)
		{
			while((ch = getchar()) != '\n' && ch != EOF);
			id = -1;
		}
		for(i=0; i < flightcount; i++)
		{
			if(flights[i].flight_id==id)
			{
				found = i;
				break;
			}
		}
		if(found==-1)
		{
			printf("\nFLIGHT NOT FOUND !\n");
			return;
		}
		printf("\n1. Airline Name\n");
		printf("2. Flight Number\n");
		printf("3. Departure City\n");
		printf("4. Arrival City\n");
		printf("5. Flight Date\n");
		printf("6. Flight Time\n");
		printf("7. Ticket Price\n");
		printf("8. Total Seats\n");
		printf("Select what you want to update: ");
		if(scanf("%d", &choice) != 1)
		{
			while((ch = getchar()) != '\n' && ch != EOF);
			choice = -1;
		}
		switch(choice)
		{
			case 1:
				printf("Enter New Airline Name: ");
				scanf(" %59[^\n]", flights[found].airline);
				break;
			case 2:
				printf("Enter New Flight Number: ");
				scanf(" %19[^\n]", flights[found].flight_num);
				break;
			case 3:
				printf("Enter New Departure City: ");
				scanf(" %39[^\n]", flights[found].departure);
				break;
			case 4:
				printf("Enter New Arrival City: ");
				scanf(" %39[^\n]", flights[found].arrival);
				break;
			case 5:
				printf("Enter New Flight Date: ");
				scanf(" %14[^\n]", flights[found].date);
				break;
			case 6:
				printf("Enter New Flight Time: ");
				scanf(" %14[^\n]", flights[found].time);
				break;
			case 7:
				printf("Enter New Ticket Price: ");
				if(scanf("%f", &price) != 1 || price <= 0)
				{
					while((ch = getchar()) != '\n' && ch != EOF);
					printf("\nInvalid price. Nothing changed.\n");
					return;
				}
				flights[found].price = price;
				break;
			case 8:
				printf("Enter New Total Seats: ");
				booked = flights[found].totalseats - flights[found].available_seats;
				if(scanf("%d", &seats) != 1 || seats <= 0 || seats < booked)
				{
					while((ch = getchar()) != '\n' && ch != EOF);
					printf("\nInvalid seat count (%d seats are already booked). Nothing changed.\n", booked);
					return;
				}
				flights[found].totalseats = seats;
				flights[found].available_seats = seats - booked;
				break;
			default:
				printf("\nInvalid Choice. Nothing changed.\n");
				return;
		}
		saveflights();
		printf("\nFLIGHT UPDATED SUCCESSFULLY !\n");
	}

void deleteFlight()
{
		int id, i, found = -1, ch;
		char answer;
		struct Flight *temp;
		if(flightcount==0)
		{
			printf("\nNo Flights Available \n");
			return;
		}
		printf("\n========DELETE FLIGHT========\n");
		printf("Enter Flight ID to delete: ");
		if(scanf("%d", &id) != 1)
		{
			while((ch = getchar()) != '\n' && ch != EOF);
			id = -1;
		}
		for(i=0; i<flightcount; i++)
		{
			if(flights[i].flight_id==id)
			{
				found = i;
				break;
			}
		}
		if(found==-1)
		{
			printf("\nFLIGHT NOT FOUND !\n");
			return;
		}
		for(i=0; i<bookingcount; i++)
		{
			if(bookings[i].flight_id==id && strcmp(bookings[i].booking_status, "Cancelled")==0)
			{
				printf("\nCannot delete: this flight has confirmed bookings. Cancel them first.\n");
				return;
			}
		}
		printf("Are you sure you want to delete flight %s (%s to %s)? (y/n): ", flights[found].flight_num, flights[found].departure, flights[found].arrival);
		scanf(" %c", &answer);
		if(answer!='y' && answer!='Y')
		{
			printf("\nDeletion cancelled.\n");
			return;
		}
		for(i=found; i<flightcount-1; i++){
			flights[i] = flights[i+1];
		}
		flightcount--;
		if(flightcount==0)
		{
			free(flights);
			flights = NULL;
		}
		else
		{
			temp = realloc(flights, flightcount * sizeof(struct Flight));
			if(temp!=NULL)
			{
				flights = temp;
			}
		}
		saveflights();
		printf("\nFLIGHT DELETED SUCCESSFULLY !\n");
	}

void registerpassenger()
{
	struct Passenger *temp;
	int ch;
	if(passengercount >= Max_passengers)
	{
		printf("\nPassenger limit reached (%d).\n", Max_passengers);
		return;
	}
	temp = realloc(passengers, (passengercount + 1) *sizeof(struct Passenger));
	if(temp == NULL)
	{
		printf("\nMemory Allocation Failed \n");
		return;
	}
	passengers = temp;
	int nextID = 2001;
	int i;
	for(i=0;i<passengercount;i++){
		if(passengers[i].passenger_id>=nextID){
			nextID=passengers[i].passenger_id+1;
		}
	}
	passengers[passengercount].passenger_id=nextID;
	printf("\n========PASSENGER REGISTRATION========\n");
	printf("Enter full name: ");
	scanf(" %39[^\n]", passengers[passengercount].passenger_name);
	printf("Enter Age: ");
	if( scanf("%d", &passengers[passengercount].passenger_age) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		passengers[passengercount].passenger_age = 0;
	}
	if(passengers[passengercount].passenger_age < 1 || passengers[passengercount].passenger_age > 120)
	{
		printf("\nInvalid age. Registration cancelled. \n");
		return;
	}
	printf("Enter Gender (M/F/O): ");
	scanf(" %c", &passengers[passengercount].passenger_gender);
	if(passengers[passengercount].passenger_gender == 'm') passengers[passengercount].passenger_gender = 'M';
	if(passengers[passengercount].passenger_gender == 'f') passengers[passengercount].passenger_gender = 'F';
	if(passengers[passengercount].passenger_gender == 'o') passengers[passengercount].passenger_gender = 'O';
	if(passengers[passengercount].passenger_gender != 'M' && passengers[passengercount].passenger_gender != 'F' && passengers[passengercount].passenger_gender != 'O')
	{
		printf("\nInavlid gender. Registration cancelled! \n");
		return;
	}
	printf("Enter Phone Number: ");
	scanf(" %19[^\n]", passengers[passengercount].phone);
	printf("Enter Email: ");
	scanf(" %59[^\n]", passengers[passengercount].email);
	if(strchr(passengers[passengercount].email, '@') == NULL)
	{
		printf("\nInvalid email. Registration cancelled. \n");
		return;
	}
	passengercount++;
	savepassengers();
	printf("\nPASSENGER REGISTERED SUCCESSFULLY!\n");
	printf("YOUR PASSENGER ID: %d\n", passengers[passengercount - 1].passenger_id);	
}

void displaypassengers()
{
	int x;
	if(passengercount == 0)
	{
		printf("\n No Passengers Registered! \n");
		return;
	}
	printf("\n========ALL PASSENGER========\n");
	printf("%-8s %-25s %-5s %-8s %-15s %-30s \n", "ID", "Name", "Age", "Gender", "Phone", " Email");
	printf("------------------------------------------\n");
	for(x=0; x<passengercount; x++)
		{
			printf("%-8d %-25s %-5d %-8c %-15s %-30s \n", passengers[x].passenger_id, passengers[x].passenger_name, passengers[x].passenger_age, passengers[x].passenger_gender, passengers[x].phone, passengers[x].email);
		}
	printf("==========================================\n");
}

void searchpassengers()
{
	int choice, i, id = -1, found = 0, ch;
	char name[40];
	if(passengercount==0)
	{
		printf("\nNo Passengers Registered\n");
		return;
	}
	printf("\n========SEARCH PASSENGERS========\n");
	printf("1. Search by Passenger ID\n");
	printf("2. Search by Name\n");
	printf("Enter your choice: ");
	if(scanf("%d", &choice) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		choice = -1;
	}
	switch(choice)
		{
			case 1:
			printf("Enter Passenger ID: ");
			if(scanf("%d", &id) != 1)
			{
				while((ch = getchar()) != '\n' && ch != EOF);
				id= -1;
			}
			break;
			case 2:
			printf("Enter Name: ");
			scanf(" %39[^\n]", name);
			break;
			default:
			printf("\nInvalid Search Choice! \n");
			return;
		}
	for(i=0; i<passengercount; i++)
		{
			if((choice==1 && passengers[i].passenger_id == id) || (choice == 2 && strstr(passengers[i].passenger_name, name) != NULL))
			{
				found++;
				printf("\n========PASSENGER FOUND========\n");
				printf("Passenger ID: %d\n", passengers[i].passenger_id);
				printf("Name: %s\n", passengers[i].passenger_name);
				printf("Age: %d\n", passengers[i].passenger_age);
				printf("Gender: %c\n", passengers[i].passenger_gender);
				printf("Phone: %s\n",passengers[i].phone);
				printf("Email: %s\n", passengers[i].email);
			}
		}
	if(found == 0)
	{
		printf("\n PASSENGER NOT FOUND! \n");
	}
}

void updatepassengers(){
	int  choice,id, i, ch, found=0,valid, newAge;
	char newEmail[60];
	if(passengercount==0){
		printf("\nNO passengers registered yet !\n");
		return;
	}
	printf("Enter Passenger ID to update: ");
	if(scanf("%d", &id) != 1){
    while((ch = getchar()) != '\n' && ch != EOF);
    printf("\nInvalid Passenger ID!\n");
    return;}
	for(i=0;i<passengercount; i++){
		if(passengers[i].passenger_id == id){
			found = 1;
			do
			{
				valid=1;
				printf("\n===================UPDATE PASSENGER DETAILS=====================\n");
				printf("1. UPDATE NAME\n");
				printf("2. UPDATE AGE\n");
				printf("3. UPDATE GENDER\n");
				printf("4. UPDATE PHONE\n");
				printf("5. UPDATE EMAIL\n");
				printf("6. BACK\n");
			printf("Enter your choice to update details: ");
			if(scanf("%d",&choice) !=1){
				while((ch=getchar()) !='\n' && ch!=EOF);
				choice=0;
				printf("\nInvalid choice\n");
				continue;
			}
			switch(choice){
				case 1:
					printf("Enter New Name: ");
					scanf(" %39[^\n]",passengers[i].passenger_name);
					break;
				case 2:
					printf("Enter New Age: ");
					if(scanf("%d",&newAge)!=1 || newAge<1 || newAge>120){
                     while((ch=getchar())!='\n' && ch!=EOF);
                    printf("\nInvalid age! Please enter age between 1 and 120\n");
                    valid=0;
                   break;
                    }
                    passengers[i].passenger_age=newAge;
					 break;
				case 3:
					printf("Enter New Gender (M/F): ");
					scanf(" %c", &passengers[i].passenger_gender);
					 if(passengers[i].passenger_gender >= 'a' &&
                    passengers[i].passenger_gender <= 'z'){
                    passengers[i].passenger_gender -= 32;
                                      }

                    if(passengers[i].passenger_gender != 'M' &&
                        passengers[i].passenger_gender != 'F'){
                         printf("\nInvalid Gender!\n");
                         valid=0;
						 break;
						 }
                        break;
				case 4:
					printf("Enter New Phone: ");
					scanf(" %19s",passengers[i].phone);
					break;
				case 5:
					printf("Enter New Email: ");
					scanf(" %59s",newEmail);
					 if(strchr(newEmail, '@') == NULL){
                      printf("\nInvalid email address!\n");
                        valid=0;
                            break;
                        }
                        strcpy(passengers[i].email, newEmail);
					break;
				case 6:
					printf("\nReturning to Admin Menu......\n");
					break;
					 
					 default:
					 	printf("\nInvalid Choice\n");
			}
			if(choice>=1 && choice<=5 && valid==1){
				savepassengers();
				printf("\nPasssenger Details Updated Successfully");
			}
		} while(choice !=6);
		break;
	}
}
	if(found == 0){
		printf("\nPassenger ID Not Found !\n");
	}
}

void deletepassengers(){
int id,i,j, found=-1, ch;
char answer;
struct Passenger *temp;
if(passengercount==0){
	printf("\nNo passenger registered !\n");
	return;
}	
printf("\n============DELETE PASSENGER=============\n");
printf("Enter Passenger ID: ");
if(scanf("%d",&id)!=1){
	while((ch = getchar())!='\n' && ch!=EOF);
	printf("\nInvalid Passenger ID\n");
	return;
}
for(i=0; i<passengercount; i++){
	if(passengers[i].passenger_id==id){
		found=i;
		break;
	}
}
	if(found == -1){
		printf("\nPassengers Not Found !");
		return;
	}
	for(j=0;j<bookingcount;j++){
		if(bookings[j].passenger_id==id){
			printf("\nCannot delete this passenger !\n");
			printf("\nPassenger has existing booking records !\n");
			return;
		}
	}
	printf("\nPassenger Name: %s\n",passengers[found].passenger_name);
	printf("Are you sur you want to delete this passenger (Y/N): ");
	scanf(" %c",&answer);
	if(answer !='Y' && answer !='y'){
		printf("\nDeletion Cancelled\n");
		return;
	}
	for(i=found; i<passengercount-1; i++){
		passengers[i]=passengers[i+1];
	}
	passengercount--;
	if(passengercount==0){
		free(passengers);
		passengers=NULL;
	}
	else{
		temp= realloc(passengers, passengercount * sizeof(struct Passenger));
		if (temp !=NULL)
		passengers=temp;
	}
savepassengers();
printf("\nPASSENGER DELETED SUCCESSFULLY !\n");
}


void bookflight()
{
	int pid, fid, seats, i, pfound = -1, ffound = -1, ch;
	char answer;
	struct Booking *temp;
	if(flightcount == 0)
	{
		printf("\nNo Fligths Available\n");
		return;
	}
	if(bookingcount >= Max_booking || paymentcount >= Max_payments)
	{
		printf("\nBooking limit reached. Cannot proceed with booking! \n");
		return;
	}
	printf("\n========BOOK FLIGHT========\n");
	printf("Enter your Passenger ID: ");
	if(scanf("%d", &pid) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		pid = -1;
	}
	for(i=0; i<passengercount; i++)
		{
			if(passengers[i].passenger_id == pid)
			{
				pfound = i;
				break;
			}
		}
	if(pfound == -1)
	{
		printf("\nPassenger ID not found. Please register first.\n");
		return;
	}
	printf("Welcome, %s!\n", passengers[pfound].passenger_name);
	displayFlights();
	printf("Enter Flight ID to book: ");
	if(scanf("%d", &fid) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		fid = -1;
	}
	for(i=0; i<flightcount; i++)
		{
		if(flights[i].flight_id == fid)
		{
			ffound = i;
			break;
		}
		}
	if(ffound == -1)
	{
		printf("\nFLIGHT NOT FOUND! \n");
		return;
	}
	if(flights[ffound].available_seats <=0)
	{
		printf("\nSorry, this flight is fully booked. \n");
		return;
	}
	printf("Enter number of seats (available: %d): ",flights[ffound].available_seats);
	if(scanf("%d", &seats) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		seats = 0;
	}
	if(seats < 1 || seats> flights[ffound].available_seats)
	{
		printf("\nInvalid number of seats. \n");
		return;
	}
	printf("\nTotal fare: Rs %.2f. Proceed to pay? (y/n): ",seats * flights[ffound].price);
	scanf(" %c", &answer);
	if(answer != 'y' && answer != 'Y')
	{
		printf("\nBooking cancelled. \n");
		return;
	}
	temp = realloc(bookings, (bookingcount + 1) * sizeof(struct Booking));
	if(temp == NULL)
	{
		printf("\nMemory Allocation Failed\n");
		return;
	}
	bookings = temp;
	bookings[bookingcount].booking_id = 3001 + bookingcount;
	bookings[bookingcount].passenger_id = pid;
	bookings[bookingcount].flight_id = fid;
	bookings[bookingcount].numberofseats = seats;
	bookings[bookingcount].total_fare = seats * flights[ffound].price;
	strcpy(bookings[bookingcount].booking_status, "Pending");
	flights[ffound].available_seats -= seats;
	bookingcount++;
	saveflights();
	savebookings();
	printf("\nBOOKING DONE. Booking ID: %d\n", bookings[bookingcount - 1].booking_id);
	processpayment();
}

void displaybookings()
{
	 int x, i, j, flightFound, visibleCount = 0;
    char *name;

    if(bookingcount == 0)
    {
        printf("\nNo Booking found \n");
        return;
    }

    // Check bookings linked to existing flights
    for(x = 0; x < bookingcount; x++)
    {
        flightFound = 0;

        for(i = 0; i < flightcount; i++)
        {
            if(flights[i].flight_id == bookings[x].flight_id)
            {
                flightFound = 1;
                break;
            }
        }

        if(flightFound)
            visibleCount++;
    }

    if(visibleCount == 0)
    {
        printf("\nNo Bookings for Available Flights Found.\n");
        return;
    }

    printf("\n========ALL BOOKINGS========\n");
    printf("%-10s %-25s %-12s %-10s %-7s %-12s %-12s\n",
    "BookingID", "Passenger", "PassengerID", "FlightID",
    "Seats", "Fare", "Status");

    printf("-----------------------------------------\n");

    for(x = 0; x < bookingcount; x++)
    {
        flightFound = 0;

        for(i = 0; i < flightcount; i++)
        {
            if(flights[i].flight_id == bookings[x].flight_id)
            {
                flightFound = 1;
                break;
            }
        }

        if(!flightFound)
            continue;

        name = "Unknown";

        for(j = 0; j < passengercount; j++)
        {
            if(passengers[j].passenger_id == bookings[x].passenger_id)
            {
                name = passengers[j].passenger_name;
                break;
            }
        }

        printf("%-10d %-25s %-12d %-10d %-7d %-12.2f %-12s\n",
        bookings[x].booking_id, name, bookings[x].passenger_id,
        bookings[x].flight_id, bookings[x].numberofseats,
        bookings[x].total_fare, bookings[x].booking_status);
    }

    printf("============================================================\n");
}

void cancelbooking()
{
	int bid, pid, i, bfound=-1, ffound = -1, pay = -1, ch;
	char answer;
	if(bookingcount == 0)
	{
		printf("\nNo Bookings Found\n");
		return;
	}
	printf("\n========CANCEL BOOKING========\n");
	printf("Enter Booking ID: ");
	if(scanf("%d", &bid) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		bid = -1;
	}
	for(i=0; i<bookingcount; i++)
		{
			if(bookings[i].booking_id == bid)
			{
				bfound = i;
				break;
			}
		}
	if(bfound == -1)
	{
		printf("\nBooking Not Found! \n");
		return;
	}
	printf("Enter your Passenger ID: ");
	if(scanf("%d", &pid) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		pid = -1;
	}
	if(bookings[bfound].passenger_id != pid)
	{
		printf("\nThis booking does not belong to that passenger ID. \n");
		return;
	}
	if(strcmp(bookings[bfound].booking_status, "Confirmed") != 0)
	{
		printf("\nOnly confirmed bookings can be cancelled (current status : %s).\n", bookings[bfound].booking_status);
		return;
	}
	printf("Are you sure you want to cancel this booking? (y/n): ");
	scanf(" %c", &answer);
	if(answer != 'y' && answer != 'Y')
	{
		printf("\nCancellation aborted. \n");
		return;
	}
	for(i=0; i<flightcount; i++)
		{
			if(flights[i].flight_id == bookings[bfound].flight_id)
			{
				ffound = i;
				break;
			}
		}
	if(ffound != -1)
	{
		flights[ffound].available_seats += bookings[bfound].numberofseats;
		saveflights();
	}
	strcpy(bookings[bfound].booking_status, "Cancelled");
	savebookings();
	for(i=0; i<paymentcount; i++)
		{
			if(payments[i].booking_id == bid)
			{
				pay = i;
				break;
			}
		}
	if(pay != -1 && payments[pay].payment_status == 'P')
	{
		payments[pay].payment_status = 'R';
		savepayments();
		printf("\nBOOKING CANCELLED. Rs %.2f will be refunded to card %s.\n", payments[pay].amount, payments[pay].paymentcard);
	}
	else
	{
		printf("\nBOOKING CANCELLED! \n");
	}
}

void generateTicket()
{
	int i, pfound = -1, ffound = -1, b;
	if(bookingcount == 0)
	{
		printf("\nNo Bookings Found\n");
		return;
	}
	b=bookingcount - 1;
	if(strcmp(bookings[b].booking_status, "Confirmed")!=0)
	{
		printf("\nNo ticket available: booking is %s.\n",bookings[b].booking_status);
		return;
	}
	for(i=0; i<passengercount; i++)
		{
			if(passengers[i].passenger_id == bookings[b].passenger_id)
			{
				pfound = i;
				break;
			}
		}
	for(i=0; i<flightcount; i++)
		{
			if(flights[i].flight_id == bookings[b].flight_id)
			{
				ffound = i;
				break;
			}
		}
	if(pfound == -1 || ffound == -1)
	{
		printf("\nTicket data is incomplete. \n");
		return;
	}
	printf("\n+---------------------------------------+\n");
	printf("                BOARDING PASS              \n");
	printf("+---------------------------------------+\n");
	printf("Booking ID : %d\n", bookings[b].booking_id);
	printf("Passenger  : %s\n", passengers[pfound].passenger_name);
	printf("Airline    : %s\n", flights[ffound].airline);
	printf("Flight No  : %s\n", flights[ffound].flight_num);
	printf("From       : %s\n", flights[ffound].departure);
	printf("To         : %s\n", flights[ffound].arrival);
	printf("Date       : %s\n", flights[ffound].date);
	printf("Time       : %s\n", flights[ffound].time);
	printf("Seats      : %d\n", bookings[b].numberofseats);
	printf("Fare Paid  : Rs. %.2f\n", bookings[b].total_fare);
	printf("Status     : %s\n", bookings[b].booking_status);
	printf("+----------------------------------------+\n");
	printf("  Please arrive 2 hours before departure.\n");
}

void processpayment()
{
	int b, i, tries, digits, valid, paid = 0, ffound = -1;
	char card[40], last4[5] = "0000";
	struct Payment *temp;
	if(bookingcount == 0)
	{
		printf("\nNo booking found to pay for. \n");
		return;
	}
	b = bookingcount - 1;
	if(strcmp(bookings[b].booking_status, "Pending") != 0)
	{
		printf("\nThe latest booking is not awaiting payment. \n");
		return;
	}
	if(paymentcount>=Max_payments){
		printf("\n Payment limit reached cannot process payment.\n");
		return;
	}
	printf("\n========PAYMENT========\n");
	printf("Booking ID : %d\n", bookings[b].booking_id);
	printf("Amount Due : Rs. %.2f\n", bookings[b].total_fare);
	for(tries = 0; tries<3 && !paid; tries++)
		{
			printf("Enter 16-digit card number (0 to cancel): ");
			if(scanf(" %39[^\n]", card) !=1){
				printf("\nInvalid Card Input !\n");
				break;
			}
			if(strcmp(card, "0") == 0)
			{
				break;
			}
			digits = 0;
			valid = 1;
			for(i=0; card[i] != '\0'; i++)
				{
					if(card[i]>='0' && card[i]<='9')
					{
						digits++;
						last4[0] = last4[1];
						last4[1] = last4[2];
						last4[2] = last4[3];
						last4[3] = card[i];
					}
					else if(card[i] != ' ' && card[i] != '-')
					{
						valid = 0;
					}
				}
			if(valid && digits == 16)
			{
				paid = 1;
			}
			else
			{
				printf("Invalid card number. \n");
			}
		}
	if(!paid)
	{
		for(i=0; i<flightcount; i++)
			{
				if(flights[i].flight_id == bookings[b].flight_id)
				{
					ffound = i;
					break;
				}
			}
		if(ffound != -1)
		{
			flights[ffound].available_seats += bookings[b].numberofseats;
			saveflights();
		}
		strcpy(bookings[b].booking_status, "Cancelled");
		savebookings();
		printf("\nPayment not completed. Booking cancelled and seats released. \n");
		return;
	}
	last4[4] = '\0';
	temp = realloc(payments, (paymentcount + 1) * sizeof(struct Payment));
	if(temp==NULL){
		printf("\nMemory Allocation Failed. Payment could not be processed\n");
		for(i=0; i<flightcount; i++){
			if(flights[i].flight_id == bookings[b].flight_id){
				flights[i].available_seats+=bookings[b].numberofseats;
				break;
			}
		}
		strcpy(bookings[b].booking_status, "Cancelled");
		saveflights();
		savebookings();
		return;
	}
	payments = temp;
	payments[paymentcount].payment_id = 4001 + paymentcount;
	payments[paymentcount].booking_id = bookings[b].booking_id;
	payments[paymentcount].amount = bookings[b].total_fare;
	snprintf(payments[paymentcount].paymentcard, sizeof(payments[paymentcount].paymentcard), "**** **** **** %s", last4);
	payments[paymentcount].payment_status = 'P';
	paymentcount++;
	strcpy(bookings[b].booking_status, "Confirmed");
	savepayments();
	savebookings();
	printf("\nPAYMENT SUCCESSFULL! \n");
	generateReceipt();
	generateTicket();
}

void generateReceipt()
{
	int p, i;
	char *name = "unknown";
	if(paymentcount == 0)
	{
		printf("\nNo Payment found. \n");
		return;
	}
	p = paymentcount - 1;
	for(i=0; i<bookingcount; i++)
		{
			if(bookings[i].booking_id == payments[p].booking_id)
			{
				int j;
				for(j=0; j<passengercount; j++)
					{
						if(passengers[j].passenger_id == bookings[i].passenger_id)
						{
							name = passengers[j].passenger_name;
							break;
						}
					}
				break;
			}
		}
	printf("\n+---------------------------------------------+\n");
	printf("               PAYMENT RECEIPT                +\n");
	printf("+---------------------------------------------+\n");
	printf("Payment ID  : %d\n", payments[p].payment_id);
	printf("Booking ID  : %d\n", payments[p].booking_id);
	printf("Passenger   : %s\n", name);
	printf("Amount      : Rs. %.2f\n", payments[p].amount);
	printf("Card        : %s\n", payments[p].paymentcard);
	printf("Status      : %s\n", payments[p].payment_status == 'P' ? "Paid" : "Refunded");
	printf("+---------------------------------------------+\n");
}

void displayPayments()
{
	int x;
	if(paymentcount == 0)
	{
		printf("\nNo Payment Records Found\n");
		return;
	}
	printf("\n========ALL PAYMENTS========\n");
	printf("%-11s %-11s %-12s %-22s %-10s\n", "PaymentID", "BookingID", "Amount", "Card", "Status");
	printf("-------------------------------\n");
	for(x=0; x<paymentcount; x++)
		{
		printf("%-11d %-11d %-12.2f %-22s %-10s\n", payments[x].payment_id, payments[x].booking_id, payments[x].amount, payments[x].paymentcard, payments[x].payment_status == 'P'? "Paid" : "Refunded");
		}
	printf("===============================\n");
}

void generateReports()
{
	int i, b, confirmed = 0, cancelled = 0, pending = 0, seatsSold = 0, sold;
	float revenue = 0, refunds = 0, flightRevenue;
	float netRevenue;
	printf("\n========SYSTEM REPORT========\n");
	for(i=0; i<bookingcount; i++)
		{
		if(strcmp(bookings[i].booking_status, "Confirmed") ==0)
		{
			confirmed++;
			seatsSold += bookings[i].numberofseats;
		}
		else if(strcmp(bookings[i].booking_status, "Cancelled")==0)
		{
			cancelled++;
		}
		else
		{
			pending++;
		}
		}
	for(i=0; i<paymentcount; i++)
		{
			  revenue += payments[i].amount;

            if(payments[i].payment_status == 'R'){
             refunds += payments[i].amount;
                                           }
		}
		netRevenue = revenue-refunds;
	printf("Total Flights      : %d\n", flightcount);
	printf("Total Passengers   : %d\n", passengercount);
	printf("Total Bookings     : %d\n", bookingcount);
	printf("Confirmed          : %d\n", confirmed);
	printf("Cancelled          : %d\n", cancelled);
	printf("Pending            : %d\n", pending);
	printf("Seats Sold(active) : %d\n", seatsSold);
	printf("Net Revenue      : Rs. %.2f\n", netRevenue);
	printf("Total Refunded     : Rs. %.2f\n", refunds);
	if(flightcount>0)
	{
		printf("\n--------Revenue per Flight--------\n");
		printf("%-8s %-12s %-15s %-15s %-8s %-12s\n", "ID", "Flight No", "From", "To", "Sold", "Revenue");
		printf("------------------------------------\n");
		for(i=0; i<flightcount; i++)
			{
				sold = 0;
				flightRevenue = 0;
				for(b=0; b<bookingcount; b++)
					{
						if(bookings[b].flight_id == flights[i].flight_id && strcmp(bookings[b].booking_status, "Confirmed")==0)
						{
							sold += bookings[b].numberofseats;
							flightRevenue += bookings[b].total_fare;
						}
					}
				printf("%-8d %-12s %-15s %-15s %-8d %-12.2f\n", flights[i].flight_id, flights[i].flight_num, flights[i].departure, flights[i].arrival, sold, flightRevenue);
			}
		printf("=======================================\n");
	}
}

void loadflights()
{
	FILE *fp = fopen("flights.dat", "rb");
	int n = 0;
	if(fp == NULL) return;
	if(fread(&n, sizeof(int), 1, fp) ==1 && n>0 && n<=Max_Flights)
	{
	flights = malloc(n * sizeof(struct Flight));
	if(flights != NULL)
	{
		if(fread(flights, sizeof(struct Flight), n, fp) == (size_t)n)
		{
			flightcount = n;
		}
		else
		{
			free(flights);
			flights = NULL;
		}
	}
}
fclose(fp);
}

void saveflights()
{
	FILE *fp = fopen("flights.dat", "wb");
	if(fp == NULL)
	{
		printf("\nWarningg: could not save flights.dat\n");
		return;
	}
	fwrite(&flightcount, sizeof(int), 1, fp);
	if(flightcount>0) fwrite(flights, sizeof(struct Flight), flightcount, fp);
	fclose(fp);
}

void loadpassengers()
{
	FILE *fp = fopen("passengers.dat", "rb");
	int n = 0;
	if (fp == NULL) return;
	if(fread(&n, sizeof(int), 1, fp) == 1 && n>0 && n<=Max_passengers)
	{
		passengers = malloc(n * sizeof(struct Passenger));
		if(passengers != NULL)
		{
			if(fread(passengers, sizeof(struct Passenger), n, fp) == (size_t)n)
			{
				passengercount = n;
			}
			else
			{
				free(passengers);
				passengers = NULL;
			}
		}
	}
	fclose(fp);
}

void savepassengers()
{
	FILE *fp = fopen("passengers.dat", "wb");
	if(fp == NULL)
	{
		printf("\nWarning: couldnot save passengers.dat\n");
		return;
	}
	fwrite(&passengercount, sizeof(int), 1, fp);
	if(passengercount>0) fwrite(passengers, sizeof(struct Passenger), passengercount, fp);
	fclose(fp);
}
void loadbookings()
{
	FILE *fp = fopen("bookings.dat", "rb");
	int n = 0;
	if(fp==NULL) return;
	if(fread(&n, sizeof(int), 1, fp)==1 && n>0 && n<=Max_booking)
	{
		bookings = malloc(n * sizeof(struct Booking));
		if(bookings != NULL)
		{
			if(fread(bookings, sizeof(struct Booking), n , fp) == (size_t)n)
			{
				bookingcount = n;
			}
			else
			{
				free(bookings);
				bookings = NULL;
			}
		}
	}
	fclose(fp);
}
void savebookings()
{
	FILE *fp = fopen("bookings.dat", "wb");
	if(fp == NULL)
	{
		printf("\nWarning: could not save booking.dat\n");
		return;
	}
	fwrite(&bookingcount, sizeof(int), 1, fp);
	if(bookingcount>0) fwrite(bookings, sizeof(struct Booking), bookingcount, fp);
	fclose(fp);
}

void loadpayments()
{
	FILE *fp = fopen("payments.dat", "rb");
	int n = 0;
	if(fp == NULL) return;
	if(fread(&n, sizeof(int), 1, fp) ==1 && n>0 && n<=Max_payments)
	{
		payments = malloc(n * sizeof(struct Payment));
		if(payments!=NULL)
		{
			if(fread(payments, sizeof(struct Payment), n, fp) == (size_t)n)
			{
				paymentcount = n;
			}
			else
			{
				free(payments);
				payments = NULL;
			}
		}
	}
	fclose(fp);
}

void savepayments()
{
	FILE *fp = fopen("payments.dat", "wb");
	if(fp == NULL)
	{
		printf("\nWarning: coul not save payments.dat\n");
		return;
	}
	fwrite(&paymentcount, sizeof(int), 1, fp);
	if(paymentcount>0) fwrite(payments, sizeof(struct Payment), paymentcount, fp);
	fclose(fp);
}
