#include "library.h"
Book *find_book(Book *b,int id)
{
    if (!b || b->id == id) return b;
    return find_book(id < b->id ? b->left : b->right,id);
}
Book *insert_book(Book *b,int id,const char *title)
{
    if (!b) {
        b = allocate(sizeof *b);
        b->id = id;
        snprintf(b->title,sizeof b->title,"%s",title);
    } else if (id < b->id) {
        b->left = insert_book(b->left,id,title);
    } else if (id > b->id) {
        b->right = insert_book(b->right,id,title);
    }
    return b;
}
/* Detach the smallest node without freeing its queue or payload. */
static Book *detach_min(Book *b,Book **minimum)
{
    if (!b->left) {
        *minimum = b;
        return b->right;
    }
    b->left = detach_min(b->left,minimum);
    return b;
}
Book *delete_book(Book *b,int id)
{
    if (!b) return NULL;
    if (id < b->id) b->left = delete_book(b->left,id);
    else if (id > b->id) b->right = delete_book(b->right,id);
    else {
        Book *replacement;
        if (!b->left) replacement = b->right;
        else if (!b->right) replacement = b->left;
        else {
            Book *right = detach_min(b->right,&replacement);
            replacement->left = b->left;
            replacement->right = right;
        }
        free(b);
        return replacement;
    }
    return b;
}
static void print_book(Book *b)
{
    printf("%d | %s | %s",b->id,b->title,b->borrower ? "대출 중" : "대출 가능");
    if (b->borrower) printf(" (회원 %d)",b->borrower);
    if (b->front) printf(" | 예약 1순위 %d",b->front->member);
    puts("");
}
void list_books(Book *b)
{
    if (!b) return;
    list_books(b->left);
    print_book(b);
    list_books(b->right);
}
int search_title(Book *b,const char *word)
{
    if (!b) return 0;
    int count=search_title(b->left,word);
    if (strstr(b->title,word)) { print_book(b); count++; }
    return count+search_title(b->right,word);
}
void free_books(Book *b)
{
    if (!b) return;
    free_books(b->left);
    free_books(b->right);
    while (b->front) free(take_front(b));
    free(b);
}
