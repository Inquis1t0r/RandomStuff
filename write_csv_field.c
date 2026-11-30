#include <stdio.h>
#include <string.h>

typedef struct {
    const char *name;
    int age;
    const char *city;
} Person;

/* Writes a string as a CSV field, quoting if needed per RFC 4180. */
static void write_csv_field(FILE *fp, const char *value) {
    int needs_quotes = 0;
    for (const char *p = value; *p; p++) {
        if (*p == ',' || *p == '"' || *p == '\n' || *p == '\r') {
            needs_quotes = 1;
            break;
        }
    }

    if (!needs_quotes) {
        fputs(value, fp);
        return;
    }

    fputc('"', fp);
    for (const char *p = value; *p; p++) {
        if (*p == '"') {
            fputc('"', fp); /* Escape internal quotes by doubling them */
        }
        fputc(*p, fp);
    }
    fputc('"', fp);
}

int main(void) {
    const char *filename = "people.csv";
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("Failed to open CSV file");
        return 1;
    }

    Person records[] = {
        {"Alice Smith", 29, "Boston"},
        {"Bob, Jr.", 34, "New York, NY"},
        {"Charlie \"Chuck\" Lee", 41, "Chicago"}
    };
    size_t count = sizeof(records) / sizeof(records[0]);

    /* Write header row */
    fprintf(fp, "Name,Age,City\n");

    /* Write data rows */
    for (size_t i = 0; i < count; i++) {
        write_csv_field(fp, records[i].name);
        fputc(',', fp);
        fprintf(fp, "%d", records[i].age);
        fputc(',', fp);
        write_csv_field(fp, records[i].city);
        fputc('\n', fp);
    }

    if (fclose(fp) != 0) {
        perror("Failed to close CSV file");
        return 1;
    }

    printf("Wrote %zu rows to %s\n", count, filename);
    return 0;
}
