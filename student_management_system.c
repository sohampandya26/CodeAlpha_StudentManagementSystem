#include <stdio.h>
#include <stdlib.h>

// Structure to store student details
struct Student
{
    int id;
    char name[50];
    float marks;
};

// Function to Add Student
void addStudent()
{
    FILE *fp;
    struct Student s;

    // Open file in append mode
    fp = fopen("students.dat", "ab");

    printf("\nEnter Student ID: ");
    scanf("%d", &s.id);

    printf("Enter Student Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Student Marks: ");
    scanf("%f", &s.marks);

    // Write student record to file
    fwrite(&s, sizeof(s), 1, fp);

    fclose(fp);

    printf("\nStudent Added Successfully!\n");
}

// Function to Display Students
void displayStudents()
{
    FILE *fp;
    struct Student s;

    fp = fopen("students.dat", "rb");

    if(fp == NULL)
    {
        printf("\nNo Records Found!\n");
        return;
    }

    printf("\n========== Student Records ==========\n");

    // Read all records from file
    while(fread(&s, sizeof(s), 1, fp))
    {
        printf("\nStudent ID : %d", s.id);
        printf("\nName       : %s", s.name);
        printf("\nMarks      : %.2f\n", s.marks);
    }

    fclose(fp);
}

// Function to Search Student
void searchStudent()
{
    FILE *fp;
    struct Student s;
    int id, found = 0;

    fp = fopen("students.dat", "rb");

    if(fp == NULL)
    {
        printf("\nNo Records Found!\n");
        return;
    }

    printf("\nEnter Student ID to Search: ");
    scanf("%d", &id);

    // Search record by ID
    while(fread(&s, sizeof(s), 1, fp))
    {
        if(s.id == id)
        {
            printf("\nStudent Found!\n");
            printf("ID    : %d\n", s.id);
            printf("Name  : %s\n", s.name);
            printf("Marks : %.2f\n", s.marks);

            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("\nStudent Not Found!\n");
    }

    fclose(fp);
}

// Function to Update Student
void updateStudent()
{
    FILE *fp;
    struct Student s;
    int id, found = 0;

    fp = fopen("students.dat", "rb+");

    if(fp == NULL)
    {
        printf("\nNo Records Found!\n");
        return;
    }

    printf("\nEnter Student ID to Update: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp))
    {
        if(s.id == id)
        {
            printf("Enter New Name: ");
            scanf(" %[^\n]", s.name);

            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            // Move file pointer back one record
            fseek(fp, -sizeof(s), SEEK_CUR);

            // Overwrite old record
            fwrite(&s, sizeof(s), 1, fp);

            found = 1;

            printf("\nStudent Updated Successfully!\n");
            break;
        }
    }

    if(found == 0)
    {
        printf("\nStudent Not Found!\n");
    }

    fclose(fp);
}

// Function to Delete Student
void deleteStudent()
{
    FILE *fp, *temp;
    struct Student s;
    int id, found = 0;

    fp = fopen("students.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if(fp == NULL)
    {
        printf("\nNo Records Found!\n");
        return;
    }

    printf("\nEnter Student ID to Delete: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp))
    {
        if(s.id != id)
        {
            fwrite(&s, sizeof(s), 1, temp);
        }
        else
        {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if(found)
        printf("\nStudent Deleted Successfully!\n");
    else
        printf("\nStudent Not Found!\n");
}

// Main Function
int main()
{
    int choice;

    while(1)
    {
        printf("\n==============================");
        printf("\n STUDENT MANAGEMENT SYSTEM");
        printf("\n==============================");

        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Delete Student");
        printf("\n6. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                printf("\nThank You!\n");
                exit(0);

            default:
                printf("\nInvalid Choice!");
        }
    }

    return 0;
} 