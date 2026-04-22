/**
 * Definition for singly-linked list.
 * struct ListNode {
 * int val;
 * struct ListNode *next;
 * };
 */
struct ListNode* reverseList(struct ListNode* head) {
 if(head==NULL||head->next==NULL)return head;
 struct ListNode* prev=NULL;
 struct ListNode* present=head;
 struct ListNode* nextp=head->next;
 while(present->next!=NULL){
 present->next=prev;
 prev=present;
 present=nextp;
 nextp=nextp->next;
 }
 present->next=prev;
 return present;
}
