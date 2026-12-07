
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <errno.h>

#define MAX 5

struct Order {
    int id, qty;
    char name[50], item[50];
    double price;
};

struct Order q[MAX], cq[MAX], dq[MAX];
int f=-1, r=-1, cf=-1, cr=-1, df=-1, dr=-1;
int cn=0, dn=0, nextId=1;

/* Safe input function */
int input(char s[], int size) {
    int ch;
    if (!fgets(s,size,stdin)) return 0;
    if (strchr(s,'\n')) {
        s[strcspn(s,"\n")]='\0';
    } else {
        while ((ch=getchar())!='\n' && ch!=EOF);
        puts("Input too long!");
        return -1;
    }
    return 1;
}

/* Read text */
int getText(char msg[], char s[]) {
    int i,ok;
    do {
        printf("%s",msg);
        if (!input(s,50)) return 0;
        if (strlen(s)==49) puts("Try shorter text.");
        ok=0;
        for(i=0;s[i];i++)
            if(!isspace((unsigned char)s[i])) ok=1;
        if(!ok) puts("Cannot be empty!");
    } while(!ok || strlen(s)==49);
    return 1;
}

/* Read integer */
int getNum(char msg[], int min, int max, int *v) {
    char s[100],*end;
    long n;
    while(1) {
        printf("%s",msg);
        if(!input(s,100)) return 0;
        errno=0;
        n=strtol(s,&end,10);
        while(isspace((unsigned char)*end)) end++;
        if(end!=s && !*end && errno!=ERANGE &&
           n>=min && n<=max) {
            *v=(int)n;
            return 1;
        }
        puts("Invalid number. Try again.");
    }
}

/* Read price */
int getPrice(double *p) {
    char s[100],*end;
    double n;
    while(1) {
        printf("Price (1-10000): ");
        if(!input(s,100)) return 0;
        errno=0;
        n=strtod(s,&end);
        while(isspace((unsigned char)*end)) end++;
        if(end!=s && !*end && errno!=ERANGE &&
           n>=1 && n<=10000) {
            *p=n;
            return 1;
        }
        puts("Invalid price!");
    }
}

/* Case-insensitive comparison */
int equal(char a[], char b[]) {
    int i=0;
    while(a[i] && b[i]) {
        if(tolower((unsigned char)a[i])!=
           tolower((unsigned char)b[i])) return 0;
        i++;
    }
    return a[i]==b[i];
}

/* Check duplicate orders */
int duplicate(char name[], char item[]) {
    int i,k;
    for(i=f;i!=-1 && i<=r;i++)
        if(equal(q[i].name,name) && equal(q[i].item,item))
            return 1;
    for(i=0;i<cn;i++) {
        k=(cf+i)%MAX;
        if(equal(cq[k].name,name) && equal(cq[k].item,item))
            return 1;
    }
    for(i=0;i<dn;i++) {
        k=(df+i)%MAX;
        if(equal(dq[k].name,name) && equal(dq[k].item,item))
            return 1;
    }
    return 0;
}

/* Enter order details */
int create(struct Order *o) {
    if(!getText("Customer name: ",o->name)) return 0;
    if(!getText("Food item: ",o->item)) return 0;
    if(!getNum("Quantity (1-50): ",1,50,&o->qty)) return 0;
    if(!getPrice(&o->price)) return 0;
    if(duplicate(o->name,o->item)) {
        puts("Duplicate order!");
        return 0;
    }
    o->id=nextId++;
    return 1;
}

/* Display an order */
void show(struct Order o) {
    printf("%-5d %-15s %-15s %-5d %-10.2f %.2f\n",
    o.id,o.name,o.item,o.qty,o.price,o.qty*o.price);
}

/* Add takeaway order using Queue */
void addTakeaway(void) {
    struct Order o;
    if(r==MAX-1) { puts("Queue FULL!"); return; }
    if(!create(&o)) return;
    if(f==-1) f=0;
    q[++r]=o;
    puts("Takeaway order added!");
}

/* Add dine-in order using Circular Queue */
void addDinein(void) {
    struct Order o;
    if(cn==MAX) { puts("Circular Queue FULL!"); return; }
    if(!create(&o)) return;
    if(cn==0) cf=0;
    cr=(cr+1)%MAX;
    cq[cr]=o;
    cn++;
    puts("Dine-in order added!");
}

/* Add urgent order at Deque front */
void addUrgent(void) {
    struct Order o;
    if(dn==MAX) { puts("Deque FULL!"); return; }
    if(!create(&o)) return;
    if(dn==0) df=dr=0;
    else df=(df-1+MAX)%MAX;
    dq[df]=o;
    dn++;
    puts("Urgent order added!");
}

/* Add normal order at Deque rear */
void addNormal(void) {
    struct Order o;
    if(dn==MAX) { puts("Deque FULL!"); return; }
    if(!create(&o)) return;
    if(dn==0) df=dr=0;
    else dr=(dr+1)%MAX;
    dq[dr]=o;
    dn++;
    puts("Normal order added!");
}

/* Serve takeaway */
void serveQueue(void) {
    if(f==-1) { puts("Queue EMPTY!"); return; }
    show(q[f]);
    printf("Bill: Rs. %.2f\n",q[f].qty*q[f].price);
    if(++f>r) f=r=-1;
}

/* Serve dine-in */
void serveCircular(void) {
    if(!cn) { puts("Circular Queue EMPTY!"); return; }
    show(cq[cf]);
    printf("Bill: Rs. %.2f\n",cq[cf].qty*cq[cf].price);
    if(--cn==0) cf=cr=-1;
    else cf=(cf+1)%MAX;
}

/* Serve special order from Deque front */
void serveDeque(void) {
    if(!dn) { puts("Deque EMPTY!"); return; }
    show(dq[df]);
    printf("Bill: Rs. %.2f\n",dq[df].qty*dq[df].price);
    if(--dn==0) df=dr=-1;
    else df=(df+1)%MAX;
}

/* Cancel special order from Deque rear */
void cancelDeque(void) {
    if(!dn) { puts("Deque EMPTY!"); return; }
    printf("Cancelled ID: %d\n",dq[dr].id);
    if(--dn==0) df=dr=-1;
    else dr=(dr-1+MAX)%MAX;
}

/* Display all pending orders */
void displayAll(void) {
    int i;
    puts("\nID    Customer        Item            Qty   Price      Total");
    puts("\nTAKEAWAY QUEUE");
    for(i=f;i!=-1 && i<=r;i++) show(q[i]);
    puts("\nDINE-IN CIRCULAR QUEUE");
    for(i=0;i<cn;i++) show(cq[(cf+i)%MAX]);
    puts("\nSPECIAL DEQUE");
    for(i=0;i<dn;i++) show(dq[(df+i)%MAX]);
}

/* Display front and rear values */
void status(void) {
    if(f==-1) puts("Queue: Empty");
    else printf("Queue Front=%d Rear=%d\n",q[f].id,q[r].id);

    if(!cn) puts("Circular Queue: Empty");
    else printf("Circular Front=%d Rear=%d\n",cq[cf].id,cq[cr].id);

    if(!dn) puts("Deque: Empty");
    else printf("Deque Front=%d Rear=%d\n",dq[df].id,dq[dr].id);
}

/* Main menu */
int main(void) {
    int ch;
    do {
        puts("\n=== RESTAURANT MANAGEMENT ===");
        puts("1. Add Takeaway");
        puts("2. Add Dine-in");
        puts("3. Add Urgent Order");
        puts("4. Add Normal Special");
        puts("5. Serve Takeaway");
        puts("6. Serve Dine-in");
        puts("7. Serve Special");
        puts("8. Cancel Last Special");
        puts("9. Show All Orders");
        puts("0. Exit");

        if(!getNum("Enter choice: ",0,9,&ch)) break;

        switch(ch) {
            case 1: addTakeaway(); break;
            case 2: addDinein(); break;
            case 3: addUrgent(); break;
            case 4: addNormal(); break;
            case 5: serveQueue(); break;
            case 6: serveCircular(); break;
            case 7: serveDeque(); break;
            case 8: cancelDeque(); break;
            case 9: displayAll(); break;
            case 0: puts("Thank you!"); break;
        }
        if(ch!=0) status();
    } while(ch!=0);
    return 0;
}
