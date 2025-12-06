#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOGIN_FILE "credentials.txt"
#define STUD_FILE "students.dat"
#define MARKS_FILE "marks.dat"
#define ATT_FILE "attendance.dat"

struct Student { int roll; char name[50]; char course[50]; };
struct Marks { int roll; float m1,m2,m3; };
struct Attendance { int roll,present,total; };

char currentUser[50], currentRole[10];

// Input validation
int inputInt(){int x;while(1){if(scanf("%d",&x)==1)return x;printf("Invalid number! Try again: ");while(getchar()!='\n');}}
float inputFloat(){float x;while(1){if(scanf("%f",&x)==1)return x;printf("Invalid number! Try again: ");while(getchar()!='\n');}}

// Prototypes
int login(char role[]);
void registerAccount();
void resetPassword();

void adminMenu();
void studentMenu();

void addStudent(); void viewStudents(); void searchStudent();
void updateStudent(); void deleteStudent();

void addMarks(); void viewMarks();
void addAttendance(); void viewAttendance();

//----------------------------------------------------------
//                 MAIN MENU INTERFACE
//----------------------------------------------------------
int main(){
    int choice;

    while(1){
        printf("\n======================================\n");
        printf("      STUDENT RECORD MANAGEMENT       \n");
        printf("======================================\n");
        printf("1) Admin Login\n");
        printf("2) Student Login\n");
        printf("3) Register New Account\n");
        printf("4) Forgot Password\n");
        printf("0) Exit\n");
        printf("Enter choice: ");

        choice = inputInt();

        if(choice==1){
            if(login("admin")) adminMenu();
        }
        else if(choice==2){
            if(login("student")) studentMenu();
        }
        else if(choice==3) registerAccount();
        else if(choice==4) resetPassword();
        else if(choice==0){ printf("Exiting...\n"); exit(0); }
        else printf("Invalid option! Try again.\n");
    }
    return 0;
}

//----------------------------------------------------------
//                        LOGIN
//----------------------------------------------------------
int login(char role[]){
    char user[50], pass[50], fUser[50], fPass[50], fRole[10];

    printf("\n========== LOGIN (%s) ==========\n", role);
    printf("Username: "); fflush(stdin); scanf("%s",user);
    printf("Password: "); fflush(stdin); scanf("%s",pass);

    FILE *fp = fopen(LOGIN_FILE,"r");
    if(!fp){
        printf("No accounts exist. Register first.\n");
        return 0;
    }

    while(fscanf(fp,"%s %s %s",fUser,fPass,fRole)==3){
        if(strcmp(user,fUser)==0 && strcmp(pass,fPass)==0 && strcmp(role,fRole)==0){
            strcpy(currentUser,user);
            strcpy(currentRole,role);
            fclose(fp);
            printf("Login Successful ✔\n");
            return 1;
        }
    }
    fclose(fp);
    printf("❌ Login failed — wrong credentials or role\n");
    return 0;
}

//----------------------------------------------------------
//                   ACCOUNT CREATION
//----------------------------------------------------------
void registerAccount(){
    char u[50], p[50], role[10];
    int r;

    printf("\n====== REGISTER ACCOUNT ======\n");
    printf("Choose Role:\n1) Admin\n2) Student\n");
    r=inputInt();

    if(r==1) strcpy(role,"admin");
    else strcpy(role,"student");

    printf("New Username: "); fflush(stdin); scanf("%s",u);
    printf("New Password: "); fflush(stdin); scanf("%s",p);

    FILE *fp=fopen(LOGIN_FILE,"a");
    fprintf(fp,"%s %s %s\n",u,p,role);
    fclose(fp);

    printf("Account Created Successfully ✔ (%s)\n",role);
}

//----------------------------------------------------------
//                   RESET PASSWORD
//----------------------------------------------------------
void resetPassword(){
    char user[50], newPass[50], u[50], p[50], r[10]; int found=0;

    printf("\n====== RESET PASSWORD ======\nUsername: "); scanf("%s",user);

    FILE *fp=fopen(LOGIN_FILE,"r");
    FILE *tmp=fopen("temp.txt","w");

    while(fscanf(fp,"%s %s %s",u,p,r)==3){
        if(strcmp(u,user)==0){
            printf("Enter new password: "); scanf("%s",newPass);
            fprintf(tmp,"%s %s %s\n",u,newPass,r);
            found=1;
        }
        else fprintf(tmp,"%s %s %s\n",u,p,r);
    }
    fclose(fp); fclose(tmp);

    remove(LOGIN_FILE); rename("temp.txt",LOGIN_FILE);

    if(found) printf("Password Reset Successfully ✔\n");
    else printf("User not found ❌\n");
}

//----------------------------------------------------------
//                   ADMIN MENU
//----------------------------------------------------------
void adminMenu(){
    int c;
    while(1){
        printf("\n========== ADMIN PANEL ==========\n");
        printf("1) Add Student\n2) View Students\n3) Search\n4) Update\n5) Delete\n");
        printf("6) Add Marks\n7) View Marks\n8) Add Attendance\n9) View Attendance\n");
        printf("0) Logout\nEnter choice: ");

        c=inputInt();
        if(c==1)addStudent();
        else if(c==2)viewStudents();
        else if(c==3)searchStudent();
        else if(c==4)updateStudent();
        else if(c==5)deleteStudent();
        else if(c==6)addMarks();
        else if(c==7)viewMarks();
        else if(c==8)addAttendance();
        else if(c==9)viewAttendance();
        else if(c==0)return;
        else printf("Invalid option!\n");
    }
}

//----------------------------------------------------------
//                   STUDENT MENU
//----------------------------------------------------------
void studentMenu(){
    int c;
    while(1){
        printf("\n========== STUDENT PANEL ==========\n");
        printf("1) View Students\n2) Search Student\n");
        printf("3) View Marks\n4) View Attendance\n0) Logout\nChoose: ");

        c=inputInt();
        if(c==1)viewStudents();
        else if(c==2)searchStudent();
        else if(c==3)viewMarks();
        else if(c==4)viewAttendance();
        else if(c==0)return;
        else printf("Invalid option!\n");
    }
}

//----------------------------------------------------------
//                STUDENT FUNCTIONS
//----------------------------------------------------------
void addStudent(){
    struct Student s;
    FILE *fp=fopen(STUD_FILE,"ab");

    printf("Roll: "); s.roll=inputInt();
    printf("Name: "); scanf("%s",s.name);
    printf("Course: "); scanf("%s",s.course);

    fwrite(&s,sizeof(s),1,fp);
    fclose(fp);
    printf("Student Added ✔\n");
}

void viewStudents(){
    struct Student s; FILE *fp=fopen(STUD_FILE,"rb");
    if(!fp){printf("No records.\n");return;}
    printf("\n--- STUDENT LIST ---\n");
    while(fread(&s,sizeof(s),1,fp))
        printf("Roll:%d  Name:%s  Course:%s\n",s.roll,s.name,s.course);
    fclose(fp);
}

void searchStudent(){
    int r; printf("Enter Roll: "); r=inputInt();
    struct Student s; FILE *fp=fopen(STUD_FILE,"rb");
    while(fread(&s,sizeof(s),1,fp))
        if(s.roll==r) printf("FOUND — %d %s %s\n",s.roll,s.name,s.course);
    fclose(fp);
}

void updateStudent(){
    int r; printf("Enter Roll to update: "); r=inputInt();
    struct Student s; FILE *fp=fopen(STUD_FILE,"rb+");
    while(fread(&s,sizeof(s),1,fp)){
        if(s.roll==r){
            printf("New Name: "); scanf("%s",s.name);
            printf("New Course: "); scanf("%s",s.course);
            fseek(fp,-sizeof(s),SEEK_CUR); fwrite(&s,sizeof(s),1,fp);
        }
    }
    fclose(fp); printf("Update Done ✔\n");
}

void deleteStudent(){
    int r; printf("Enter Roll to delete: "); r=inputInt();
    struct Student s; FILE *fp=fopen(STUD_FILE,"rb"),*tmp=fopen("temp.dat","wb");
    while(fread(&s,sizeof(s),1,fp)) if(s.roll!=r) fwrite(&s,sizeof(s),1,tmp);
    fclose(fp); fclose(tmp); remove(STUD_FILE); rename("temp.dat",STUD_FILE);
    printf("Deleted ✔\n");
}

//----------------------------------------------------------
//                MARKS & ATTENDANCE
//----------------------------------------------------------
void addMarks(){
    struct Marks m; FILE*fp=fopen(MARKS_FILE,"ab");
    printf("Roll: "); m.roll=inputInt();
    printf("Marks1 Marks2 Marks3: "); m.m1=inputFloat(); m.m2=inputFloat(); m.m3=inputFloat();
    fwrite(&m,sizeof(m),1,fp); fclose(fp); printf("Marks added ✔\n");
}

void viewMarks(){
    struct Marks m; FILE*fp=fopen(MARKS_FILE,"rb");
    printf("\n--- MARK LIST ---\n");
    while(fread(&m,sizeof(m),1,fp))
        printf("Roll:%d  %.1f %.1f %.1f\n",m.roll,m.m1,m.m2,m.m3);
    fclose(fp);
}

void addAttendance(){
    struct Attendance a; FILE*fp=fopen(ATT_FILE,"ab");
    printf("Roll: "); a.roll=inputInt();
    printf("Present/Total: "); a.present=inputInt(); a.total=inputInt();
    fwrite(&a,sizeof(a),1,fp); fclose(fp); printf("Attendance added ✔\n");
}

void viewAttendance(){
    struct Attendance a; FILE*fp=fopen(ATT_FILE,"rb");
    printf("\n--- ATTENDANCE ---\n");
    while(fread(&a,sizeof(a),1,fp)){
        float per=(a.total>0)?(a.present*100.0f/a.total):0;
        printf("Roll:%d  %d/%d (%.1f%%)\n",a.roll,a.present,a.total,per);
    }
    fclose(fp);
}
