//Member-1
#include <stdio.h>
#include <string.h>
char *blood[]={"A+","A-","B+","B-","AB+","AB-","O+","O-"};
char *hospital[]={"Medical College Hospital","General Hospital","Maa-O-Shishu Hospital"};

struct Donor{int id;char name[50];int age;char bloodGroup[5];char phone[20];int eligible;};
struct Request{int id;char patientName[50];char patientPhone[20];char bloodGroup[5];char hospital[50];int status;};
struct Donor donors[100];int donorCount=0;
struct Request requests[100];int requestCount=0;

void registerDonor(){
 struct Donor d;printf("\nEnter donor name: ");scanf(" %[^\n]",d.name);
 printf("Enter age: ");scanf("%d",&d.age);
 if(d.age<18){printf("Registration not allowed. Age must be 18 or above.\n");return;}
 printf("\nBlood Groups:\n");for(int i=0;i<8;i++)printf("%d. %s\n",i+1,blood[i]);
 int c;printf("Choose blood group: ");scanf("%d",&c);
 if(c<1||c>8){printf("Invalid choice!\n");return;}
 strcpy(d.bloodGroup,blood[c-1]);printf("Enter phone number: ");scanf("%s",d.phone);
 d.id=donorCount+1;d.eligible=1;donors[donorCount]=d;donorCount++;
 printf("\nRegistration successful!\nYour Donor ID is: %d\n",d.id);
}

//Member-2
void healthCheck(){
 printf("\n----- DONOR HEALTH CHECKUP -----\nPlease answer honestly. (1=Yes,0=No)\n");
 int disease,smokeAlcohol,std;
 printf("\n1. Do you have any disease? (1/0): ");scanf("%d",&disease);
 printf("2. Do you smoke or drink alcohol? (1/0): ");scanf("%d",&smokeAlcohol);
 printf("3. Do you have any STDs? (1/0): ");scanf("%d",&std);
 if(disease==1||smokeAlcohol==1||std==1){printf("\nSorry! You are NOT eligible to donate blood.\n");return;}
 printf("\nCongratulations! You are eligible to donate.\nPlease come for CBC test.\n");
 printf("\nSelect Hospital for CBC Test:\n");for(int i=0;i<3;i++)printf("%d. %s\n",i+1,hospital[i]);
 int h;printf("Choose hospital: ");scanf("%d",&h);
 if(h<1||h>3){printf("Invalid hospital!\n");return;}
 printf("\nDo you want to do the test? (1=Yes,0=No): ");int confirm;scanf("%d",&confirm);
 if(confirm==1)printf("\nGreat! Your CBC test is booked at %s.\nPlease come tomorrow morning with your Donor ID.\n",hospital[h-1]);
 else printf("\nOkay, no problem. You can come later when ready.\n");
}
//Member-3
void bloodRequest(){
 struct Request r;printf("\n----- BLOOD REQUEST -----\nEnter patient name: ");scanf(" %[^\n]",r.patientName);
 printf("Enter patient phone: ");scanf("%s",r.patientPhone);
 printf("\nSelect Blood Group:\n");for(int i=0;i<8;i++)printf("%d. %s\n",i+1,blood[i]);
 int b;printf("Choose blood group: ");scanf("%d",&b);
 if(b<1||b>8){printf("Invalid blood group!\n");return;}
 strcpy(r.bloodGroup,blood[b-1]);
 printf("\nSelect Hospital:\n");for(int i=0;i<3;i++)printf("%d. %s\n",i+1,hospital[i]);
 int h;printf("Choose hospital: ");scanf("%d",&h);
 if(h<1||h>3){printf("Invalid hospital!\n");return;}
 strcpy(r.hospital,hospital[h-1]);r.id=requestCount+1;r.status=0;requests[requestCount]=r;requestCount++;
 printf("\nRequest saved! Request ID: %d\nPatient: %s | %s | %s | %s\nAdmin will check and contact you soon.\n",r.id,r.patientName,r.patientPhone,r.bloodGroup,r.hospital);
}
//Member-4
void adminPanel(){
 char pass[20];printf("\n----- ADMIN LOGIN -----\nPassword: ");scanf("%s",pass);
 if(strcmp(pass,"1234")!=0){printf("Wrong password! Access denied.\n");return;}
 printf("Login successful!\n");int choice;
 do{
  printf("\n----- ADMIN PANEL -----\n1. View All Donors\n2. View All Requests\n3. Check Match & Contact Donor\n4. Exit Admin\nEnter choice: ");scanf("%d",&choice);
  if(choice==1){
   if(donorCount==0)printf("\nNo donors registered yet.\n");
   else{printf("\n----- ALL DONORS -----\n");for(int i=0;i<donorCount;i++)printf("\nID: %d | %s | %s | %s\n",donors[i].id,donors[i].name,donors[i].bloodGroup,donors[i].phone);}
  }else if(choice==2){
   if(requestCount==0)printf("\nNo requests yet.\n");
   else{printf("\n----- ALL REQUESTS -----\n");for(int i=0;i<requestCount;i++)printf("\nRequest ID: %d | Patient: %s | Phone: %s | Blood: %s | Hospital: %s | Status: %s\n",requests[i].id,requests[i].patientName,requests[i].patientPhone,requests[i].bloodGroup,requests[i].hospital,requests[i].status?"Donor Found":"Pending");}
  }else if(choice==3){
   if(requestCount==0){printf("\nNo requests to check.\n");continue;}
   printf("\n--- REQUESTS LIST ---\n");for(int i=0;i<requestCount;i++)printf("%d. %s - %s - %s\n",requests[i].id,requests[i].patientName,requests[i].bloodGroup,requests[i].hospital);
   int reqId;printf("Enter Request ID to check: ");scanf("%d",&reqId);
   int foundReq=-1;for(int i=0;i<requestCount;i++)if(requests[i].id==reqId)foundReq=i;
   if(foundReq==-1){printf("Request not found!\n");continue;}
   struct Request *r=&requests[foundReq];
   printf("\nChecking Request ID %d: Patient %s needs %s at %s\n",r->id,r->patientName,r->bloodGroup,r->hospital);
   int found=0;
   for(int i=0;i<donorCount;i++){if(strcmp(donors[i].bloodGroup,r->bloodGroup)==0){printf("\nDonor Found!\nDonor: %s | Phone: %s\nAdmin: Contact donor %s at %s to come immediately to %s for patient %s (%s).\n",donors[i].name,donors[i].phone,donors[i].name,donors[i].phone,r->hospital,r->patientName,r->patientPhone);found=1;break;}}
   if(found==1){r->status=1;printf("Status updated: Donor Found\n");}
   else{printf("\nDonor Not Found!\nAdmin: No donor available for %s. Patient %s will be notified.\n",r->bloodGroup,r->patientName);}
  }else if(choice==4){printf("Exiting Admin Panel...\n");}
  else{printf("Invalid choice!\n");}
 }while(choice!=4);
}
int main(){
 int choice;
 do{
  printf("\n========== LIFELINK ==========\n1. Register as Donor\n2. Donor Health Checkup\n3. Request Blood\n4. Admin Login\n5. Exit\n\nEnter your choice: ");scanf("%d",&choice);
  switch(choice){case 1:registerDonor();break;case 2:healthCheck();break;case 3:bloodRequest();break;case 4:adminPanel();break;case 5:printf("\nThank you for using LifeLink!\n");break;default:printf("\nInvalid choice. Try again.\n");}
 }while(choice!=5);
 return 0;
}
