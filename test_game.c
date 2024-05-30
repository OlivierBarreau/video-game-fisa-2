#include <CUnit/Basic.h>
#include "liste.h"

/* Déclaration des prototypes des fonctions de test */
void test_create_case(void);
void test_delete_case(void);
void test_create_liste(void);
void test_liste_head(void);
void test_liste_tail(void);
void test_liste_next(void);
void test_liste_length(void);
void test_liste_previous(void);
void test_get_liste_object(void);
void test_delete_liste_case(void);
void test_delete_liste(void);
void test_insert_liste(void);

/* Implémentation des fonctions de test */
void test_create_case(void)
{
    Element obj = (Element)malloc(sizeof(int)); // Supposons que Element soit un pointeur vers int
    *(int *)obj = 42;
    Case *c = create_case(obj, NULL, NULL);
    CU_ASSERT_PTR_NOT_NULL(c);
    CU_ASSERT_PTR_EQUAL(c->object, obj);
    CU_ASSERT_PTR_NULL(c->previous);
    CU_ASSERT_PTR_NULL(c->next);
    free(c);
    free(obj);
}

void test_delete_case(void)
{
    Element obj = (Element)malloc(sizeof(int));
    *(int *)obj = 42;
    Case *c = create_case(obj, NULL, NULL);
    c = delete_case(c);
    CU_ASSERT_PTR_NULL(c);
    free(obj);
}

void test_create_liste(void)
{
    Liste l = create_liste();
    CU_ASSERT_PTR_NOT_NULL(l);
    CU_ASSERT_PTR_NULL(l->object);
    CU_ASSERT_PTR_NULL(l->previous);
    CU_ASSERT_PTR_NULL(l->next);
    delete_case(l);
}

void test_liste_head(void)
{
    Liste l = create_liste();
    Element obj = (Element)malloc(sizeof(int));
    *(int *)obj = 42;
    l = insert_liste(obj, l);
    Liste head = liste_head(l);
    CU_ASSERT_PTR_NOT_NULL(head);
    CU_ASSERT_PTR_NULL(head->previous);
    delete_liste(head);
    free(obj);
}

void test_liste_tail(void)
{
    Liste l = create_liste();
    Element obj = (Element)malloc(sizeof(int));
    *(int *)obj = 42;
    l = insert_liste(obj, l);
    Liste tail = liste_tail(l);
    CU_ASSERT_PTR_NOT_NULL(tail);
    CU_ASSERT_PTR_NULL(tail->next);
    delete_liste(l);
    free(obj);
}

void test_liste_next(void)
{
    Liste l = create_liste();
    Element obj1 = (Element)malloc(sizeof(int));
    *(int *)obj1 = 42;
    Element obj2 = (Element)malloc(sizeof(int));
    *(int *)obj2 = 43;
    l = insert_liste(obj1, l);
    l = insert_liste(obj2, l);
    Liste next = liste_next(l);
    CU_ASSERT_PTR_NOT_NULL(next);
    CU_ASSERT_PTR_EQUAL(next->object, obj2);
    delete_liste(l);
    free(obj1);
    free(obj2);
}

void test_liste_length(void)
{
    Liste l = create_liste();
    Element obj1 = (Element)malloc(sizeof(int));
    *(int *)obj1 = 42;
    Element obj2 = (Element)malloc(sizeof(int));
    *(int *)obj2 = 43;
    l = insert_liste(obj1, l);
    l = insert_liste(obj2, l);
    int length = liste_length(l);
    CU_ASSERT_EQUAL(length, 2);
    delete_liste(l);
    free(obj1);
    free(obj2);
}

void test_liste_previous(void)
{
    Liste l = create_liste();
    Element obj1 = (Element)malloc(sizeof(int));
    *(int *)obj1 = 42;
    Element obj2 = (Element)malloc(sizeof(int));
    *(int *)obj2 = 43;
    l = insert_liste(obj1, l);
    l = insert_liste(obj2, l);
    Liste next = liste_next(l);
    Liste previous = liste_previous(next);
    CU_ASSERT_PTR_NOT_NULL(previous);
    CU_ASSERT_PTR_EQUAL(previous->object, obj1);
    delete_liste(l);
    free(obj1);
    free(obj2);
}

void test_get_liste_object(void)
{
    Liste l = create_liste();
    Element obj = (Element)malloc(sizeof(int));
    *(int *)obj = 42;
    l = insert_liste(obj, l);
    Element obj_returned = get_liste_object(l);
    CU_ASSERT_PTR_EQUAL(obj_returned, obj);
    delete_liste(l);
    free(obj);
}

void test_delete_liste_case(void)
{
    Liste l = create_liste();
    Element obj = (Element)malloc(sizeof(int));
    *(int *)obj = 42;
    l = insert_liste(obj, l);
    l = delete_liste_case(l);
    CU_ASSERT_PTR_NULL(l);
    free(obj);
}

void test_delete_liste(void)
{
    Liste l = create_liste();
    Element obj1 = (Element)malloc(sizeof(int));
    *(int *)obj1 = 42;
    Element obj2 = (Element)malloc(sizeof(int));
    *(int *)obj2 = 43;
    l = insert_liste(obj1, l);
    l = insert_liste(obj2, l);
    l = delete_liste(l);
    CU_ASSERT_PTR_NULL(l);
    free(obj1);
    free(obj2);
}

void test_insert_liste(void)
{
    Liste l = create_liste();
    Element obj1 = (Element)malloc(sizeof(int));
    *(int *)obj1 = 42;
    Element obj2 = (Element)malloc(sizeof(int));
    *(int *)obj2 = 43;
    l = insert_liste(obj1, l);
    l = insert_liste(obj2, l);
    CU_ASSERT_EQUAL(liste_length(l), 2);
    Liste head = liste_head(l);
    CU_ASSERT_PTR_EQUAL(get_liste_object(head), obj1);
    Liste tail = liste_tail(l);
    CU_ASSERT_PTR_EQUAL(get_liste_object(tail), obj2);
    delete_liste(l);
    free(obj1);
    free(obj2);
}

int main(void)
{
    CU_initialize_registry();

    CU_pSuite pSuite = CU_add_suite("Suite de tests pour les fonctions de liste", 0, 0);
    CU_add_test(pSuite, "test de create_case", test_create_case);
    CU_add_test(pSuite, "test de delete_case", test_delete_case);
    CU_add_test(pSuite, "test de create_liste", test_create_liste);
    CU_add_test(pSuite, "test de liste_head", test_liste_head);
    CU_add_test(pSuite, "test de liste_tail", test_liste_tail);
    CU_add_test(pSuite, "test de liste_next", test_liste_next);
    CU_add_test(pSuite, "test de liste_length", test_liste_length);
    CU_add_test(pSuite, "test de liste_previous", test_liste_previous);
    CU_add_test(pSuite, "test de get_liste_object", test_get_liste_object);
    CU_add_test(pSuite, "test de delete_liste_case", test_delete_liste_case);
    CU_add_test(pSuite, "test de delete_liste", test_delete_liste);
    CU_add_test(pSuite, "test de insert_liste", test_insert_liste);

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();

    CU_cleanup_registry();
    return CU_get_error();
}
