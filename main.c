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
		printf("\n==========================================");
		printf("FLIGHT BOOKING AND AIRLINE MANAGEMENT SYSTEM");
		printf("==========================================\n");
		printf("1. ADMIN LOGIN\n");
		printf("2. PASSENGER REGISTRATION\n");
		printf("3. SEARCH FLIGHTS\n");
		printf("4. BOOK FLIGHT");
		printf("5. CANCEL BOOKING");
		printf("6. GENERATE REPORTS");
		printf("7. VIEW AVALAIBLE FLIGHTS\n");
		printf("8. EXIT SYSTEM\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);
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
		scanf("%s", &user_name);
		printf("Enter Password: ");
		scanf("%s", &password);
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
		int choice;
		do{
			printf("\n********** ADMIN DASHBOARD **************\n");
			printf("1. ADD NEW FLIGHT\n");
			printf("2. SEARCH FLIGHT\n");
			printf("3. UPDATE FLIGHT\n");
			printf("4. DELETE FLIGHT\n");
			printf("5. VIEW ALL PASSENGERS\n");
			printf("6. VIEW ALL BOOKINGS\n");
			printf("7. VIEW ALL PAYMENTS\n");
			printf("8. VIEW PAYMENT RECORDS\n");
			printf("9. VIEW REVENUE REPORT\n");
			printf("10. LOGOUT\n");
			printf("Select any one option from above to proceed: ");
			scanf("%d", &choice);
			switch(choice){
				case 1:
					addFlight();
					break;
				case 2:
					displayFlights();
					break;
				case 3:
					searchFlight();
					break;
				case 4:
					updateFlight();
					break;
				case 5:
					deleteFlight();
					break;
				case 6:
					displaypassengers();
					break;
				case 7:
					displaybookings();
					break;
				case 8:
					displayPayments();
					break;
				case 9:
					generateReports();
					break;
				case 10:
					printf("\nAdmin Logged Out Successfully !\n");
					break;
					default:
						printf("\nInvalid Choice ! Enter a number between(1-10)\n");
			}
		} while(choice!=10);
	} 
	
	void addFlight(){
		struct Flight * temp;
		temp = realloc(flights,(flightcount + 1) * sizeof(struct Flight));
		if(temp==NULL){
			printf("\nMemory Allocation Failed\n");
			return ;
		}
		flights =  temp;
		flights [flightcount].flight_id=1001 + flightcount;
		printf("\n========== ADD NEW FLIGHT ============\n");
		printf("Enter Airline Name: ");
		scanf("%59[^\n]", flights[flightcount].airline);
		printf("Enter Flight Number: ");
		scanf("%19[^\n]", flights[flightcount].flight_num);
		printf("Enter Departure City: ");
		scanf("%39[^\n]", flights[flightcount].departure);
		printf("Enter Arrival City: ");
		scanf("%39[^\n]", flights[flightcount].arrival);
		printf("Enter Flight Date: ");
		scanf("%14[^\n]", flights[flightcount].date);
		printf("Enter Flight Time: ");
		scanf("%14[^\n]", flights[flightcount].time);
		printf("Enter Ticket Price: ");
		scanf("%f", &flights[flightcount].price);
		printf("Enter Total Seats: ");
		scanf("%d", &flights[flightcount].totalseats);
		flights[flightcount].available_seats = flights[flightcount].totalseats;
		flightcount++;
		printf("\nFLIGHT ADDED SUCCESSFULLY !\n");
		printf("FLIGHT ID: %d\n", flights[flightcount].flight_id);
	}
	void displayFlights(){
		int x;
		if(flightcount==0){
			printf("\nNo Available Flights\n");
			return;
		}
		printf("\n============= AVAILABLE FLIGHTS ==============");
		printf("%-8s %-20s %-12s %-15s %-15s %-12s %-10s %-10s\n","id", "airline", "Flight No", "From","To", "DATE", "PRICE", "SEATS");
		printf("------------------------------------------------------------------------------------------------------------------\n");
		for(x=0; x<flightcount;x++){
			printf("%-8d %-20s %-12s %-15s %-15s %-12s %-10f %-10d\n", flights[x].flight_id, flights[x].airline, flights[x].flight_num, flights[x].departure, flights[x].arrival, flights[x].date, flights[x].price,flights[x].available_seats);
			printf("\n=================================================================================================================================\n");
		}
	}
	void searchFlight(){
		int choice , i , found=0;
		int id;
		char flightNo[15];
		char departure[40] , destination[40] , date[15];
		if(flightcount==0){
			printf("\n No Flights Available");
			return;
		}
		printf("\n=========== SEARCH FLIGHTS =============");
		printf("1. Search by Flight ID\n");
		printf("2. Search by Flight Number\n");
		printf("3. Search by  Route\n");
		printf("4. Search by Date\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);
		switch(choice){
			case 1:
				printf("Enter Flight ID: ");
				scanf("%d", &id);
				break;
			case 2:
				printf("Enter Flight Number: ");
				scanf("%19s", &flightNo);
				break;
			case 3:
				printf("Enter Departure City: ");
				scanf("%39[^\n]", departure);
				printf("Enter Destination City: ");
				scanf("%39[^\n]", destination);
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
