#include "library.h"
void reserve_book(int id,int member)
{
    Book *b=find_book(root,id);
    if (!b || !b->borrower) { puts("대출 중인 도서만 예약 가능"); return; }
    if (b->borrower==member) { puts("현재 대출자는 예약 불가"); return; }
    for (Reservation *r=b->front;r;r=r->next)
        if (r->member==member) { puts("중복 예약 거부"); return; }
    Reservation *r=allocate(sizeof *r);
    r->member=member;
    if (b->rear) b->rear->next=r;
    else b->front=r;
    b->rear=r;
    push_action(RESERVE,id,member,NULL);
    puts("예약 완료");
}
void show_queue(Book *b)
{
    if (!b) { puts("없는 도서"); return; }
    if (!b->front) { puts("예약 없음"); return; }
    int rank=1;
    for (Reservation *r=b->front;r;r=r->next)
        printf("%d순위: 회원 %d\n",rank++,r->member);
}
Reservation *take_front(Book *b)
{
    Reservation *r=b->front;
    if (!r) return NULL;
    b->front=r->next;
    if (!b->front) b->rear=NULL;
    r->next=NULL;
    return r;
}
void restore_front(Book *b,Reservation *r)
{
    if (!r) return;
    r->next=b->front;
    b->front=r;
    if (!b->rear) b->rear=r;
}
void remove_tail(Book *b)
{
    if (!b->rear) return;
    Reservation *r=b->front;
    if (r==b->rear) { free(r); b->front=b->rear=NULL; return; }
    while (r->next!=b->rear) r=r->next;
    free(b->rear);
    b->rear=r;
    r->next=NULL;
}
