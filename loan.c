#include "library.h"
Record *history = NULL;
void add_record(int id,int member,int returned)
{
    Record *r = allocate(sizeof *r);
    r->id=id; r->member=member; r->returned=returned;
    r->next=history;
    history=r;
}
void remove_record(void)
{
    if (history) {
        Record *r=history;
        history=r->next;
        free(r);
    }
}
void show_history(int member)
{
    int count=0;
    for (Record *r=history;r;r=r->next) {
        if (!member || r->member==member) {
            printf("도서 %d | 회원 %d | %s\n",r->id,r->member,r->returned?"반납":"대출");
            count++;
        }
    }
    if (!count) puts("기록 없음");
}
void loan_book(int id,int member)
{
    Book *b=find_book(root,id);
    if (!b) { puts("없는 도서"); return; }
    if (b->borrower) { puts("이미 대출 중"); return; }
    if (b->front && b->front->member!=member) {
        puts("예약 1순위 회원만 대출 가능"); return;
    }
    Reservation *taken=take_front(b);
    b->borrower=member;
    add_record(id,member,0);
    push_action(LOAN,id,member,taken);
    puts("대출 완료");
}
void return_book(int id)
{
    Book *b=find_book(root,id);
    if (!b || !b->borrower) { puts("반납할 대출 없음"); return; }
    int member=b->borrower;
    b->borrower=0;
    add_record(id,member,1);
    push_action(RETURN,id,member,NULL);
    puts("반납 완료");
    if (b->front) printf("예약 1순위 회원 %d 안내\n",b->front->member);
}
