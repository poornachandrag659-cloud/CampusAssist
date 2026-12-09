
/* CampusAssist - Data Structures Group Project
   Build: gcc -std=c11 -O2 -Wall campusassist.c -o campusassist
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAXS 1000
#define MAXB 1000
#define MAXL 3000
#define MAXC 3000
#define HASH 2003
#define STR 80

typedef struct { int id; char name[STR], dept[STR], email[STR]; float cgpa; int active; } Student;
typedef struct { int id; char title[STR], author[STR]; int total, available, active; } Book;
typedef struct { int sid,bid,active; long seq; } Loan;
typedef struct { int sid,bid,active; long seq; } Reservation;
typedef struct { int id,sid,priority,status; char category[STR],description[256]; long seq; } Complaint;
/* priority: 4 critical, 3 high, 2 medium, 1 low; status 0 pending,1 progress,2 resolved */
Student students[MAXS]; Book books[MAXB]; Loan loans[MAXL]; Reservation reservations[MAXL]; Complaint complaints[MAXC];
int ns=0,nb=0,nl=0,nr=0,nc=0, hashTable[HASH]; long sequenceNo=0; int nextComplaint=1;
const char *FILES[]={"students.dat","books.dat","loans.dat","reservations.dat","complaints.dat","meta.dat"};

void pauseScreen(void){ printf("\nPress ENTER to continue..."); int c; while((c=getchar())!='\n'&&c!=EOF){} getchar(); }
void line(void){ puts("------------------------------------------------------------"); }
void readLine(const char *p,char *b,size_t n){ printf("%s",p); if(fgets(b,(int)n,stdin)){ b[strcspn(b,"\n")]=0; } }
int readInt(const char *p){ char b[64]; readLine(p,b,sizeof b); return atoi(b); }
float readFloat(const char *p){ char b[64]; readLine(p,b,sizeof b); return (float)atof(b); }
int hashId(int id){ unsigned int x=(unsigned int)id; return (int)(x%HASH); }
void rebuildHash(void){ for(int i=0;i<HASH;i++)hashTable[i]=-1; for(int i=0;i<ns;i++)if(students[i].active){int h=hashId(students[i].id); while(hashTable[h]!=-1)h=(h+1)%HASH; hashTable[h]=i;} }
int findStudent(int id){ int h=hashId(id),start=h; while(hashTable[h]!=-1){int i=hashTable[h]; if(students[i].active&&students[i].id==id)return i; h=(h+1)%HASH; if(h==start)break;} return -1; }
int findBookId(int id){for(int i=0;i<nb;i++)if(books[i].active&&books[i].id==id)return i;return -1;}
int findBookTitle(const char *s){for(int i=0;i<nb;i++)if(books[i].active&&strstr(books[i].title,s))return i;return -1;}
int validStudent(int id){return findStudent(id)>=0;}
void saveData(void){
#define SAVE(file,arr,count,type) do{FILE*f=fopen(file,"wb");if(f){fwrite(&(count),sizeof(int),1,f);fwrite(arr,sizeof(type),(count),f);fclose(f);}}while(0)
 SAVE("students.dat",students,ns,Student); SAVE("books.dat",books,nb,Book); SAVE("loans.dat",loans,nl,Loan); SAVE("reservations.dat",reservations,nr,Reservation); SAVE("complaints.dat",complaints,nc,Complaint);
 FILE*f=fopen("meta.dat","wb");if(f){fwrite(&sequenceNo,sizeof sequenceNo,1,f);fwrite(&nextComplaint,sizeof nextComplaint,1,f);fclose(f);}
}
void loadOne(const char*file,void*arr,int*count,size_t size,int cap){FILE*f=fopen(file,"rb");if(!f)return;int n=0;if(fread(&n,sizeof n,1,f)==1&&n>=0&&n<=cap){*count=n;fread(arr,size,n,f);}fclose(f);}
void loadData(void){loadOne("students.dat",students,&ns,sizeof(Student),MAXS);loadOne("books.dat",books,&nb,sizeof(Book),MAXB);loadOne("loans.dat",loans,&nl,sizeof(Loan),MAXL);loadOne("reservations.dat",reservations,&nr,sizeof(Reservation),MAXL);loadOne("complaints.dat",complaints,&nc,sizeof(Complaint),MAXC);FILE*f=fopen("meta.dat","rb");if(f){fread(&sequenceNo,sizeof sequenceNo,1,f);fread(&nextComplaint,sizeof nextComplaint,1,f);fclose(f);}rebuildHash();}
void showStudent(int i){printf("%-8d %-24s %-16s %-6.2f %s\n",students[i].id,students[i].name,students[i].dept,students[i].cgpa,students[i].email);}
void addStudent(void){if(ns==MAXS){puts("Student capacity full.");return;}Student s={0};s.id=readInt("Student ID: ");if(s.id<=0||findStudent(s.id)>=0){puts("Invalid/duplicate ID.");return;}readLine("Name: ",s.name,STR);readLine("Department: ",s.dept,STR);readLine("Email: ",s.email,STR);s.cgpa=readFloat("CGPA (0-10): ");if(s.cgpa<0||s.cgpa>10){puts("Invalid CGPA.");return;}s.active=1;students[ns++]=s;rebuildHash();saveData();puts("Student registered.");}
void updateStudent(void){int id=readInt("Student ID: "),i=findStudent(id);if(i<0){puts("Not found.");return;}readLine("New name: ",students[i].name,STR);readLine("New department: ",students[i].dept,STR);readLine("New email: ",students[i].email,STR);float g=readFloat("New CGPA: ");if(g>=0&&g<=10)students[i].cgpa=g;saveData();puts("Updated.");}
void removeStudent(void){int id=readInt("Student ID: "),i=findStudent(id);if(i<0){puts("Not found.");return;}for(int j=0;j<nl;j++)if(loans[j].active&&loans[j].sid==id){puts("Cannot remove: student has an active loan.");return;}students[i].active=0;for(int j=0;j<nr;j++)if(reservations[j].active&&reservations[j].sid==id)reservations[j].active=0;rebuildHash();saveData();puts("Removed.");}
int cmpName(const void*a,const void*b){const Student*x=a,*y=b;return strcmp(x->name,y->name);}
int cmpCgpa(const void*a,const void*b){const Student*x=a,*y=b;return (x->cgpa<y->cgpa)?1:(x->cgpa>y->cgpa?-1:0);}
void listStudents(void){Student tmp[MAXS];int n=0;for(int i=0;i<ns;i++)if(students[i].active)tmp[n++]=students[i];int o=readInt("Order 1=ID 2=name 3=CGPA: ");if(o==2)qsort(tmp,n,sizeof(Student),cmpName);else if(o==3)qsort(tmp,n,sizeof(Student),cmpCgpa);puts("ID       NAME                     DEPARTMENT       CGPA   EMAIL");for(int i=0;i<n;i++)printf("%-8d %-24s %-16s %-6.2f %s\n",tmp[i].id,tmp[i].name,tmp[i].dept,tmp[i].cgpa,tmp[i].email);printf("Total: %d\n",n);}
void addBook(void){if(nb==MAXB)return;Book b={0};b.id=readInt("Book ID: ");if(b.id<=0||findBookId(b.id)>=0){puts("Invalid/duplicate ID.");return;}readLine("Title: ",b.title,STR);readLine("Author: ",b.author,STR);b.total=readInt("Total copies: ");if(b.total<1){puts("Copies must be positive.");return;}b.available=b.total;b.active=1;books[nb++]=b;saveData();puts("Book added.");}
void updateBook(void){int i=findBookId(readInt("Book ID: "));if(i<0){puts("Not found.");return;}readLine("New title: ",books[i].title,STR);readLine("New author: ",books[i].author,STR);int t=readInt("New total copies (>= currently issued): ");int issued=books[i].total-books[i].available;if(t<issued){puts("Cannot set total below issued copies.");return;}books[i].total=t;books[i].available=t-issued;saveData();puts("Updated.");}
void removeBook(void){int i=findBookId(readInt("Book ID: "));if(i<0){puts("Not found.");return;}if(books[i].available!=books[i].total){puts("Cannot remove: copies issued.");return;}for(int j=0;j<nr;j++)if(reservations[j].active&&reservations[j].bid==books[i].id)reservations[j].active=0;books[i].active=0;saveData();puts("Removed.");}
void listBooks(void){puts("ID       TITLE                    AUTHOR                   TOTAL AVAILABLE");for(int i=0;i<nb;i++)if(books[i].active)printf("%-8d %-24s %-24s %-5d %d\n",books[i].id,books[i].title,books[i].author,books[i].total,books[i].available);}
int activeLoan(int sid,int bid){for(int i=0;i<nl;i++)if(loans[i].active&&loans[i].sid==sid&&loans[i].bid==bid)return i;return -1;}
int queued(int sid,int bid){for(int i=0;i<nr;i++)if(reservations[i].active&&reservations[i].sid==sid&&reservations[i].bid==bid)return 1;return 0;}
void reserveBook(int sid,int bid){if(nr==MAXL){puts("Waiting list full.");return;}if(queued(sid,bid)||activeLoan(sid,bid)){puts("Already reserved/borrowed.");return;}reservations[nr++]=(Reservation){sid,bid,1,++sequenceNo};saveData();puts("Reservation placed at end of FIFO waiting list.");}
void issueBook(int sid,int bid){int b=findBookId(bid);if(b<0){puts("Book not found.");return;}if(!validStudent(sid)){puts("Student not registered.");return;}if(activeLoan(sid,bid)){puts("This student already has this book.");return;}if(books[b].available<=0){puts("No copies available.");reserveBook(sid,bid);return;}if(nl==MAXL)return;books[b].available--;loans[nl++]=(Loan){sid,bid,1,++sequenceNo};saveData();printf("Book issued. Available copies: %d\n",books[b].available);}
void processWaiting(int bid){int best=-1;for(int i=0;i<nr;i++)if(reservations[i].active&&reservations[i].bid==bid&&validStudent(reservations[i].sid)&&(best<0||reservations[i].seq<reservations[best].seq))best=i;if(best<0)return;int b=findBookId(bid);if(b<0||books[b].available<1)return;int sid=reservations[best].sid;reservations[best].active=0;books[b].available--;loans[nl++]=(Loan){sid,bid,1,++sequenceNo};printf("Returned copy auto-issued to waiting student %d.\n",sid);}
void returnBook(int sid,int bid){int k=activeLoan(sid,bid),b=findBookId(bid);if(k<0||b<0){puts("No matching active loan.");return;}loans[k].active=0;books[b].available++;puts("Book returned.");processWaiting(bid);saveData();}
void searchBook(void){int mode=readInt("Search 1=ID 2=title: ");int i=-1;if(mode==1)i=findBookId(readInt("Book ID: "));else{char q[STR];readLine("Title keyword: ",q,STR);i=findBookTitle(q);}if(i<0)puts("No matching book.");else printf("%d | %s | %s | total %d | available %d\n",books[i].id,books[i].title,books[i].author,books[i].total,books[i].available);}
void waitingList(void){int bid=readInt("Book ID: ");int found=0;for(long seq=1;seq<=sequenceNo;seq++)for(int i=0;i<nr;i++)if(reservations[i].active&&reservations[i].bid==bid&&reservations[i].seq==seq){printf("Student %d (sequence %ld)\n",reservations[i].sid,seq);found++;}if(!found)puts("No active reservations.");}
void cancelReservation(void){int sid=readInt("Student ID: "),bid=readInt("Book ID: ");for(int i=0;i<nr;i++)if(reservations[i].active&&reservations[i].sid==sid&&reservations[i].bid==bid){reservations[i].active=0;saveData();puts("Reservation cancelled.");return;}puts("Reservation not found.");}
void myLoans(int sid){puts("Your active loans:");for(int i=0;i<nl;i++)if(loans[i].active&&loans[i].sid==sid)printf("Book ID %d\n",loans[i].bid);}
void submitComplaint(int sid){if(nc==MAXC)return;Complaint c={0};c.id=nextComplaint++;c.sid=sid;readLine("Facility/category: ",c.category,STR);readLine("Description: ",c.description,sizeof c.description);puts("Priority 4 Critical, 3 High, 2 Medium, 1 Low");c.priority=readInt("Priority: ");if(c.priority<1||c.priority>4){puts("Invalid priority.");return;}c.status=0;c.seq=++sequenceNo;complaints[nc++]=c;saveData();printf("Complaint submitted. Ticket #%d\n",c.id);}
const char*priorityName(int p){return p==4?"Critical":p==3?"High":p==2?"Medium":"Low";}
const char*statusName(int s){return s==0?"Pending":s==1?"In progress":"Resolved";}
void showComplaints(int onlyPending){int order[MAXC],n=0;for(int i=0;i<nc;i++)if(!onlyPending||complaints[i].status!=2)order[n++]=i;for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){Complaint*a=&complaints[order[i]],*b=&complaints[order[j]];if(b->priority>a->priority||(b->priority==a->priority&&b->seq<a->seq)){int t=order[i];order[i]=order[j];order[j]=t;}}for(int i=0;i<n;i++){Complaint*c=&complaints[order[i]];printf("#%d Student:%d %-12s %-12s %-12s %s\n",c->id,c->sid,c->category,priorityName(c->priority),statusName(c->status),c->description);}}
void updateComplaint(void){int id=readInt("Ticket ID: ");for(int i=0;i<nc;i++)if(complaints[i].id==id){puts("0 Pending, 1 In progress, 2 Resolved");int s=readInt("New status: ");if(s>=0&&s<=2){complaints[i].status=s;saveData();puts("Status updated.");}return;}puts("Ticket not found.");}
void checkMyComplaints(int sid){int n=0;for(int i=0;i<nc;i++)if(complaints[i].sid==sid){printf("#%d %-12s %-12s %s\n",complaints[i].id,priorityName(complaints[i].priority),statusName(complaints[i].status),complaints[i].description);n++;}if(!n)puts("No complaints.");}
void reports(void){int active=0,issued=0,res=0,pending=0;for(int i=0;i<ns;i++)active+=students[i].active;for(int i=0;i<nb;i++)if(books[i].active){res+=books[i].available;issued+=books[i].total-books[i].available;}for(int i=0;i<nc;i++)if(complaints[i].status!=2)pending++;printf("Students: %d\nAvailable book copies: %d\nIssued copies: %d\nActive reservations: ",active,res,issued);int q=0;for(int i=0;i<nr;i++)q+=reservations[i].active;printf("%d\nPending/in-progress complaints: %d\n",q,pending);puts("\nComplaints (priority order):");showComplaints(0);}
void studentMenu(int sid){for(;;){line();printf("STUDENT PORTAL - ID %d\n1 Search book\n2 View catalog\n3 Borrow book\n4 Return book\n5 Reserve book\n6 Cancel reservation\n7 My loans\n8 Submit complaint\n9 Check complaint status\n0 Logout\n",sid);int c=readInt("Choice: ");switch(c){case 1:searchBook();break;case 2:listBooks();break;case 3:issueBook(sid,readInt("Book ID: "));break;case 4:returnBook(sid,readInt("Book ID: "));break;case 5:reserveBook(sid,readInt("Book ID: "));break;case 6:cancelReservation();break;case 7:myLoans(sid);break;case 8:submitComplaint(sid);break;case 9:checkMyComplaints(sid);break;case 0:return;default:puts("Invalid choice.");}}}
void adminMenu(void){for(;;){line();puts("ADMIN PORTAL\n1 Register student\n2 Update student\n3 Remove student\n4 List/sort students\n5 Search student by ID\n6 Add book\n7 Update book\n8 Remove book\n9 List catalog\n10 Search book\n11 View waiting list\n12 Cancel reservation\n13 View pending complaints\n14 Update complaint status\n15 Reports\n0 Logout");int c=readInt("Choice: ");switch(c){case 1:addStudent();break;case 2:updateStudent();break;case 3:removeStudent();break;case 4:listStudents();break;case 5:{int i=findStudent(readInt("Student ID: "));if(i<0)puts("Not found.");else showStudent(i);break;}case 6:addBook();break;case 7:updateBook();break;case 8:removeBook();break;case 9:listBooks();break;case 10:searchBook();break;case 11:waitingList();break;case 12:cancelReservation();break;case 13:showComplaints(1);break;case 14:updateComplaint();break;case 15:reports();break;case 0:return;default:puts("Invalid choice.");}}}
int main(void){loadData();puts("========================================\n CAMPUSASSIST - CAMPUS MANAGEMENT SYSTEM\n========================================");for(;;){puts("\n1 Administrator login\n2 Student login\n0 Exit");int c=readInt("Choice: ");if(c==1){char u[STR],p[STR];readLine("Username: ",u,STR);readLine("Password: ",p,STR);if(!strcmp(u,"admin")&&!strcmp(p,"1234"))adminMenu();else puts("Invalid credentials.");}else if(c==2){int id=readInt("Student ID: ");if(validStudent(id))studentMenu(id);else puts("Student ID not registered. Contact administrator.");}else if(c==0){saveData();puts("Records saved. Goodbye.");break;}else puts("Invalid choice.");}return 0;}
