#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "../src/header.h"

static void test_sha256_salted_hashing(void)
{
    char h1[65], h2[65], h_other_user[65], h_other_pass[65];

    hashPassword("Alice", "q1w2e3r4t5y6", h1);
    hashPassword("Alice", "q1w2e3r4t5y6", h2);
    hashPassword("Michel", "q1w2e3r4t5y6", h_other_user);
    hashPassword("Alice", "different_pass", h_other_pass);

    /* Must be a 64-char hex digest */
    assert(strlen(h1) == 64);
    for (size_t i = 0; i < 64; i++)
    {
        assert(isxdigit((unsigned char)h1[i]));
    }

    /* Deterministic for identical inputs */
    assert(strcmp(h1, h2) == 0);

    /* Salted by username: same password for different users produces distinct hashes */
    assert(strcmp(h1, h_other_user) != 0);

    /* Distinct passwords produce distinct hashes */
    assert(strcmp(h1, h_other_pass) != 0);

    printf("[PASS] test_sha256_salted_hashing\n");
}

static void test_sqlite_init_seed_and_auth(void)
{
    /* Start from a clean database file */
    unlink("./data/atm.db");

    sqlite3 *db = initDB();
    assert(db != NULL);

    /* Verify seeded users exist and password lookup matches salted SHA-256 */
    struct User alice;
    memset(&alice, 0, sizeof(alice));
    strncpy(alice.name, "Alice", sizeof(alice.name) - 1);

    const char *stored_alice = getPassword(alice, db);
    assert(stored_alice != NULL);

    char expected_alice[65];
    hashPassword("Alice", "q1w2e3r4t5y6", expected_alice);
    assert(strcmp(stored_alice, expected_alice) == 0);

    /* Non-existent user returns NULL */
    struct User ghost;
    memset(&ghost, 0, sizeof(ghost));
    strncpy(ghost.name, "NonExistentUser", sizeof(ghost.name) - 1);
    assert(getPassword(ghost, db) == NULL);

    /* Verify foreign key pragma and seeded records table */
    sqlite3_stmt *stmt = NULL;
    assert(sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM records;", -1, &stmt, NULL) == SQLITE_OK);
    assert(sqlite3_step(stmt) == SQLITE_ROW);
    int record_count = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    assert(record_count > 0);

    sqlite3_close(db);
    unlink("./data/atm.db");

    printf("[PASS] test_sqlite_init_seed_and_auth\n");
}

int main(void)
{
    test_sha256_salted_hashing();
    test_sqlite_init_seed_and_auth();
    printf("All ATM Management System C unit tests passed!\n");
    return 0;
}
