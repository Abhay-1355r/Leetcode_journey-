/**
 * Definition for singly-linked list.
 * struct ListNode {
 * int val;
 * struct ListNode *next;
 * };
 */
struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
 int carry=0;
 struct ListNode*temp1=l1;
 struct ListNode*temp2=l2;
 struct ListNode* head = malloc(sizeof(struct ListNode));
 head->next=NULL;
 struct ListNode*temp=head;
 while(temp1!=NULL||temp2!=NULL||carry!=0){
 int sum=carry;
 if(temp1!=NULL){
 sum+=temp1->val;
 temp1=temp1->next;
 }
 if(temp2!=NULL){
 sum+=temp2->val;
 temp2=temp2->next;
 }
 struct ListNode* newnode=malloc(sizeof(struct ListNode));
 newnode->next=NULL;
 newnode->val=(sum)%10;
 carry=sum/10;
 temp->next=newnode;
 temp=temp->next;
 }
 return head->next;
}
