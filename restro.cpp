#include <stdio.h>
#include <string.h>

#define MAX 5

struct Order{
    int id;
    char name[20], item[20];
};

struct Order q[MAX], cq[MAX], dq[MAX];
int f=-1,r=-1, cf=0,cr=-1,cnt=0, df=0,dr=-1,dcnt=0, id=1;

int duplicate(char n[], char it[]){
    int i,k;
    for(i=f;i!=-1 && i<=r;i++)
        if(!strcmp(q[i].name,n)&&!strcmp(q[i].item,it)) return 1;

    for(i=0;i<cnt;i++){
        k=(cf+i)%MAX;
        if(!strcmp(cq[k].name,n)&&!strcmp(cq[k].item,it)) return 1;
    }

    for(i=0;i<dcnt;i++){
        k=(df+i)%MAX;
        if(!strcmp(dq[k].name,n)&&!strcmp(dq[k].item,it)) return 1;
    }
    return 0;
}

struct Order create(){
    struct Order o;
    printf("Customer: "); scanf("%s",o.name);
    printf("Item: "); scanf("%s",o.item);

    if(duplicate(o.name,o.item)){
        o.id=-1;
        printf("Duplicate Order Not Allowed!\n");
        return o;
    }
    o.id=id++;
    return o;
}

void addQueue(){
    if(r==MAX-1){ printf("Queue Full\n"); return; }
    struct Order o=create();
    if(o.id==-1) return;
    if(f==-1) f=0;
    q[++r]=o;
}

void addCircular(){
    if(cnt==MAX){ printf("Circular Queue Full\n"); return; }
    struct Order o=create();
    if(o.id==-1) return;
    cr=(cr+1)%MAX;
    cq[cr]=o;
    cnt++;
}

void addDequeFront(){
    if(dcnt==MAX){ printf("Deque Full\n"); return; }
    struct Order o=create();
    if(o.id==-1) return;
    if(dcnt==0) df=dr=0;
    else df=(df-1+MAX)%MAX;
    dq[df]=o;
    dcnt++;
}

void serveQueue(){
    if(f==-1) printf("Queue Empty\n");
    else{
        printf("Served Takeaway: %s\n",q[f].name);
        if(f==r) f=r=-1;
        else f++;
    }
}

void serveCircular(){
    if(cnt==0) printf("Circular Queue Empty\n");
    else{
        printf("Served DineIn: %s\n",cq[cf].name);
        cf=(cf+1)%MAX;
        cnt--;
    }
}

void serveDeque(){
    if(dcnt==0) printf("Deque Empty\n");
    else{
        printf("Served Special: %s\n",dq[df].name);
        df=(df+1)%MAX;
        dcnt--;
    }
}

void display(){
    int i,k;
    printf("\nTakeaway Queue\n");
    for(i=f;i!=-1 && i<=r;i++)
        printf("%d %s %s\n",q[i].id,q[i].name,q[i].item);

    printf("\nDineIn Circular Queue\n");
    for(i=0;i<cnt;i++){
        k=(cf+i)%MAX;
        printf("%d %s %s\n",cq[k].id,cq[k].name,cq[k].item);
    }

    printf("\nSpecial Deque\n");
    for(i=0;i<dcnt;i++){
        k=(df+i)%MAX;
        printf("%d %s %s\n",dq[k].id,dq[k].name,dq[k].item);
    }
}

int main(){
    int ch;
    do{
        printf("\n1.Takeaway\n2.DineIn\n3.Urgent Order\n4.Serve Takeaway");
        printf("\n5.Serve DineIn\n6.Serve Special\n7.Display\n0.Exit\n");
        scanf("%d",&ch);

        switch(ch){
            case 1:addQueue(); break;
            case 2:addCircular(); break;
            case 3:addDequeFront(); break;
            case 4:serveQueue(); break;
            case 5:serveCircular(); break;
            case 6:serveDeque(); break;
            case 7:display(); break;
        }
    }while(ch);

    return 0;
}
