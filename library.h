#ifndef LIBRARY_H
#define LIBRARY_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TEXT 100
typedef struct Reservation { int member; struct Reservation *next; } Reservation;
typedef struct Book { int id, borrower; char title[TEXT]; Reservation *front,*rear; struct Book *left,*right; } Book;
typedef struct Record { int id,member,returned; struct Record *next; } Record;
typedef enum { LOAN, RETURN, RESERVE } Kind;
typedef struct Action { Kind kind; int id,member; Reservation *taken; struct Action *next; } Action;
extern Book *root;
extern Record *history;
extern Action *actions;
void *allocate(size_t size);
Book *find_book(Book *b,int id);
Book *insert_book(Book *b,int id,const char *title);
Book *delete_book(Book *b,int id);
void list_books(Book *b);
int search_title(Book *b,const char *word);
void free_books(Book *b);
void loan_book(int id,int member);
void return_book(int id);
void show_history(int member);
void add_record(int id,int member,int returned);
void remove_record(void);
void reserve_book(int id,int member);
void show_queue(Book *b);
Reservation *take_front(Book *b);
void restore_front(Book *b,Reservation *r);
void remove_tail(Book *b);
void push_action(Kind kind,int id,int member,Reservation *taken);
void undo(void);
void clear_actions(void);
#endif
