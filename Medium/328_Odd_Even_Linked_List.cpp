/**
 * Definition for singly-linked list.
 * struct ListNode {
 * int val;
 * ListNode *next;
 * ListNode() : val(0), next(nullptr) {}
 * ListNode(int x) : val(x), next(nullptr) {}
 * ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
 ListNode* oddEvenList(ListNode* head) {
 if(head==NULL||head->next==NULL)return head;
 ListNode* temp=head;
 ListNode* heade=new ListNode();
 ListNode* temp1=heade;
 ListNode* heado=new ListNode();
 ListNode* temp2=heado;
 while(temp!=NULL){
 temp1->next=temp;
 temp=temp->next;
 temp1 = temp1->next;
 if(temp!=NULL){
 temp2->next=temp;
 temp2 = temp2->next;
 temp=temp->next;
 }
 }
 temp2->next=NULL;
 temp1->next=heado->next;
 return heade->next;
 }
};
