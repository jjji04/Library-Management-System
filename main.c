#include "library.h"
#include <limits.h>
#include <errno.h>
Book *root=NULL;
void *allocate(size_t size)
{
    void *p=calloc(1,size);
    if (!p) { fputs("메모리 부족\n",stderr); exit(EXIT_FAILURE); }
    return p;
}
static int read_line(const char *prompt,char *buf,size_t size)
{
    printf("%s",prompt);
    if (!fgets(buf,(int)size,stdin)) return 0;
    size_t n=strcspn(buf,"\r\n");
    if (buf[n]=='\0' && !feof(stdin)) {
        int c=getchar();
        if (c!='\n' && c!=EOF) {
            while ((c=getchar())!='\n' && c!=EOF) {}
            puts("입력이 너무 깁니다"); return -1;
        }
    }
    buf[n]='\0';
    return 1;
}
static int number(const char *prompt,int min)
{
    char buf[80],*end;
    for (;;) {
        int status=read_line(prompt,buf,sizeof buf);
        if (!status) return -1;
        if (status<0) continue;
        errno=0;
        long value=strtol(buf,&end,10);
        if (!errno && end!=buf && !*end && value>=min && value<=INT_MAX) return (int)value;
        puts("올바른 정수를 입력하세요");
    }
}
static void manage(void)
{
    int choice=number("1 등록 / 2 삭제 / 3 전체 목록 / 0 뒤로: ",0);
    if (choice==3) { list_books(root); return; }
    if (choice!=1 && choice!=2) return;
    int id=number("도서번호: ",1);
    if (id<0) return;
    Book *b=find_book(root,id);
    if (choice==1) {
        char title[TEXT];
        if (b) { puts("중복 번호 거부"); return; }
        if (read_line("제목: ",title,sizeof title)!=1 || !title[0]) return;
        root=insert_book(root,id,title);
        puts("등록 완료");
    } else {
        if (!b) { puts("없는 도서"); return; }
        if (b->borrower || b->front) { puts("대출 또는 예약 중 삭제 불가"); return; }
        /* Prevent undo records from referring to deleted or reused IDs. */
        for (Action *a=actions;a;a=a->next)
            if (a->id==id) { puts("되돌리기 기록이 있는 도서는 삭제 불가"); return; }
        root=delete_book(root,id);
        puts("삭제 완료");
    }
}
static void search_menu(void)
{
    int choice=number("1 번호 검색 / 2 제목 검색 / 0 뒤로: ",0);
    if (choice==1) {
        int id=number("도서번호: ",1);
        Book *b=find_book(root,id);
        if (!b) puts("없는 도서");
        else printf("%d | %s | %s\n",b->id,b->title,b->borrower?"대출 중":"대출 가능");
    } else if (choice==2) {
        char word[TEXT];
        if (read_line("키워드: ",word,sizeof word)==1 && word[0]) {
            puts("검색 결과 (일치 항목만 출력)");
            if (!search_title(root,word)) puts("일치하는 도서 없음");
        }
    }
}
static void loan_menu(void)
{
    int choice=number("1 대출 / 2 반납 / 3 전체 기록 / 4 회원별 기록 / 0 뒤로: ",0);
    if (choice==3) { show_history(0); return; }
    if (choice==4) { int m=number("회원번호: ",1); if (m>0) show_history(m); return; }
    if (choice!=1 && choice!=2) return;
    int id=number("도서번호: ",1);
    if (id<0) return;
    if (choice==2) return_book(id);
    else { int m=number("회원번호: ",1); if (m>0) loan_book(id,m); }
}
static void reserve_menu(void)
{
    int choice=number("1 예약 / 2 대기 순서 / 0 뒤로: ",0);
    if (choice!=1 && choice!=2) return;
    int id=number("도서번호: ",1);
    if (id<0) return;
    if (choice==2) show_queue(find_book(root,id));
    else { int m=number("회원번호: ",1); if (m>0) reserve_book(id,m); }
}
int main(void)
{
    root=insert_book(root,103,"자료구조");
    root=insert_book(root,101,"C 프로그래밍");
    root=insert_book(root,105,"데이터베이스");
    root=insert_book(root,102,"컴퓨터 구조");
    root=insert_book(root,104,"알고리즘");
    puts("도서관 관리 시스템");
    for (;;) {
        puts("\n1 도서 관리 | 2 검색 | 3 대출/반납 | 4 예약 | 5 되돌리기 | 0 종료");
        int choice=number("선택: ",0);
        if (choice<=0) break;
        switch (choice) {
            case 1: manage(); break;
            case 2: search_menu(); break;
            case 3: loan_menu(); break;
            case 4: reserve_menu(); break;
            case 5: undo(); break;
            default: puts("없는 메뉴");
        }
    }
    clear_actions();
    while (history) remove_record();
    free_books(root);
    puts("종료");
    return 0;
}
