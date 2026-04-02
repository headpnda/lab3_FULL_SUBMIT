
#include <sqlite3.h>
#include <stdio.h>
#include <stdlib.h>

void createTables(sqlite3 *db){
    char *err = 0;

    const char *sql =
    "CREATE TABLE IF NOT EXISTS students("
    "Student_id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "FirstName TEXT, LastName TEXT, Group_id INTEGER);"

    "CREATE TABLE IF NOT EXISTS subjects("
    "Subject_id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "Title TEXT);";

    sqlite3_exec(db, sql, 0, 0, &err);
}

void insertData(sqlite3 *db){
    char *err = 0;
    sqlite3_exec(db,
    "INSERT INTO students (FirstName,LastName,Group_id) VALUES "
    "('Ivan','Petrov',13),"
    "('Anna','Ivanova',14);",0,0,&err);
}

void showStudents(sqlite3 *db){
    sqlite3_stmt *res;
    sqlite3_prepare_v2(db,"SELECT * FROM students;",-1,&res,0);

    while(sqlite3_step(res)==SQLITE_ROW){
        printf("%d %s %s %d\n",
        sqlite3_column_int(res,0),
        sqlite3_column_text(res,1),
        sqlite3_column_text(res,2),
        sqlite3_column_int(res,3));
    }
    sqlite3_finalize(res);
}

int main(){
    sqlite3 *db;
    sqlite3_open("students.db",&db);

    createTables(db);

    int choice;
    while(1){
        printf("\n1 Insert\n2 Show\n0 Exit\n");
        scanf("%d",&choice);

        if(choice==1) insertData(db);
        if(choice==2) showStudents(db);
        if(choice==0) break;
    }

    sqlite3_close(db);
    return 0;
}
