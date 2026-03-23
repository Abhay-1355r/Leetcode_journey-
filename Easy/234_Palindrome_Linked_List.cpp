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
 bool isPalindrome(ListNode* head) {
 if(head==NULL||head->next==NULL)return true;
 ListNode* fast=head;
 ListNode* slow=head;
 while(fast!=NULL&&fast->next!=NULL){
 slow =slow->next;
 fast=fast->next->next;
 }
 ListNode* temp=slow;
 ListNode* prev=NULL;
 while(temp!=NULL){
 ListNode* front=temp->next;
 temp->next=prev;
 prev=temp;
 temp=front;
 }
 while(prev!=NULL){
 if(head->val!=prev->val)return false;
 prev=prev->next;
 head=head->next;
 }
 return true;
 }
};
