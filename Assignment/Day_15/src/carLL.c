#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int vehicleId;
    int emg; // 0/1 0-regular; 1-emergency
    struct node *next;
}CAR;

CAR *createNode();
CAR *enqueueEnd(CAR *, int);
CAR *enqueueBegin(CAR *, int );
CAR *addAfter(CAR *, int ,int );
CAR *deleteNode(CAR *, int );
CAR *addVehicle(CAR *, int, int);
void searchVehicle(CAR *, int );
void displayQueue(CAR *);


int main()
{
    CAR *head = NULL;
    int choice, id, after, emg;

    while (1) {
        printf("\n\n====== Vehicle Service Management System ======");
        printf("\n1. Add Vehicle");
        printf("\n2. Add Vehicle After Specific ID");
        printf("\n3. Remove Vehicle (Service Completed)");
        printf("\n4. Search Vehicle");
        printf("\n5. Display Service Queue");
        printf("\n6. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("\nEnter Vehicle ID: ");
            scanf("%d", &id);
            printf("Emergency? (1 = Yes, 0 = No): ");
            scanf("%d", &emg);
            head = addVehicle(head, id, emg);
            break;

        case 2:
            printf("\nEnter Existing Vehicle ID: ");
            scanf("%d", &after);
            printf("Enter New Vehicle ID: ");
            scanf("%d", &id);
            head = addAfter(head, after, id);
            break;

        case 3:
            printf("\nEnter Vehicle ID to remove: ");
            scanf("%d", &id);
            head = deleteNode(head, id);
            break;

        case 4:
            printf("\nEnter Vehicle ID to search: ");
            scanf("%d", &id);
            searchVehicle(head, id);
            break;

        case 5:
            displayQueue(head);
            break;

        case 6:
            printf("\nExiting system...\n");
            exit(0);

        default:
            printf("\nInvalid choice!");
        }
    }

    return 0;
}


CAR *createNode(){
    return (CAR *)malloc(sizeof(CAR));
}

CAR *addVehicle(CAR *head, int id, int emg)
{
    if (emg == 1)
        return enqueueBegin(head, id);   // emergency
    else
        return enqueueEnd(head, id);     // regular
}

CAR *enqueueEnd(CAR *head, int id){
    CAR *nn = createNode();
    nn->vehicleId = id;
    nn->emg = 0;
    nn->next = NULL;

    if(head == NULL){
        head = nn;
        return head;
    }
    else{
        CAR *temp = head;
        while(temp->next != NULL){
            temp = temp->next;
        }
        temp->next = nn;
    }
    return head;
}

CAR *enqueueBegin(CAR *head, int val)
{
    CAR *nn = createNode();
    nn->vehicleId = val;
    nn->emg = 1;
    nn->next = head;
    return nn;
}

CAR *addAfter(CAR *head, int after, int carID)
{
    CAR *temp = head;
    while(temp != NULL && temp->vehicleId != after)
        temp = temp->next;
    
    if(temp == NULL)
    {
        printf("\nvalue %d not found in the list",after);
        return head;
    }
    CAR *nn = createNode();
    nn->vehicleId = carID;
    nn->next = temp->next;
    temp->next = nn;
    return head;

}

CAR *deleteNode(CAR *head, int carID){
    CAR *temp = head;
    CAR *prev = NULL;

    if(head == NULL){
        printf("\nList is empty");
        return head;
    }
    if(head->vehicleId == carID){
        head = head->next;
        free(temp);
        return head;
    }

    while(temp != NULL && temp->vehicleId != carID){
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL){
        printf("\n%d Car not found in the queue", carID);
        return head;
    }

    prev->next = temp->next;
    free(temp);

    return head;
}

void displayQueue(CAR *temp){
    if (temp == NULL) {
        printf("\nService queue is empty");
        return;
    }

    printf("\nCurrent service queue: ");
    while(temp != NULL){
        printf("%d -> ", temp->vehicleId);
        temp = temp->next;
    }
    printf("NULL\n");
}

void searchVehicle(CAR *head, int carID)
{
    int pos = 1;

    while(head != NULL){
        if(head->vehicleId == carID){
            printf("\nVehicle %d found at position %d", carID, pos);
            return;
        }
        head = head->next;
        pos++;
    }

    printf("\nVehicle %d not found in the queue", carID);
}


