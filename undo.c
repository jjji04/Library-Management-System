#include "library.h"
Action *actions=NULL;
void push_action(Kind kind,int id,int member,Reservation *taken)
{
    Action *a=allocate(sizeof *a);
    a->kind=kind; a->id=id; a->member=member; a->taken=taken;
    a->next=actions;
    actions=a;
}
void undo(void)
{
    if (!actions) { puts("되돌릴 기록 없음"); return; }
    Action *a=actions;
    Book *b=find_book(root,a->id);
    if (!b) { puts("도서 없음: 취소 불가"); return; }
    actions=a->next;
    if (a->kind==LOAN) {
        b->borrower=0;
        restore_front(b,a->taken);
        remove_record();
    } else if (a->kind==RETURN) {
        b->borrower=a->member;
        remove_record();
    } else {
        remove_tail(b);
    }
    free(a);
    puts("되돌리기 완료");
}
void clear_actions(void)
{
    while (actions) {
        Action *a=actions;
        actions=a->next;
        free(a->taken);
        free(a);
    }
}
