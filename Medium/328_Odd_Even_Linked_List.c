struct ListNode* oddEvenList(struct ListNode* head) {
 if(head==NULL||head->next==NULL||head->next->next==NULL)return head;
 struct ListNode* temp=head;
 struct ListNode* temp1=head;
 struct ListNode* even=head->next;
 struct ListNode* temp2=head->next;
 while(temp2!=NULL&&temp2->next!=NULL){
 temp1->next=temp2->next;
 temp1=temp1->next;
 temp2->next=temp1->next;
 temp2=temp2->next;
 }
 temp1->next=even;
 return head;
}
