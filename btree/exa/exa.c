/*
 * Použití binárních vyhledávacích stromů.
 *
 * S využitím Vámi implementovaného binárního vyhledávacího stromu (soubory ../iter/btree.c a ../rec/btree.c)
 * implementujte triviální funkci letter_count. Všimněte si, že výstupní strom může být značně degradovaný
 * (až na úroveň lineárního seznamu). Jako typ hodnoty v uzlu stromu využijte 'INTEGER'.
 *
 */

#include "../btree.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * Vypočítání frekvence výskytů znaků ve vstupním řetězci.
 *
 * Funkce inicilializuje strom a následně zjistí počet výskytů znaků a-z (case insensitive), znaku
 * mezery ' ', a ostatních znaků (ve stromu reprezentováno znakem podtržítka '_'). Výstup je
 * uložen ve stromu (klíč vždy lowercase).
 *
 * Například pro vstupní řetězec: "abBccc_ 123 *" bude strom po běhu funkce obsahovat:
 *
 * key | value
 * 'a'     1
 * 'b'     2
 * 'c'     3
 * ' '     2
 * '_'     5
 *
 * Pro implementaci si můžete v tomto souboru nadefinovat vlastní pomocné funkce.
 */

// funkce převzatá z test_utils
bst_node_content_t __create_integer_content(int value)
{
    bst_node_content_t result = {.type = INTEGER, .value = malloc(sizeof(int))};
    *((int *)(result.value)) = value;
    return result;
}

void letter_count(bst_node_t **tree, char *input)
{
    if (input == NULL)
    {
        return;
    }

    // TODO this is failing segfaulting
    if (*tree != NULL)
    {
        bst_dispose(tree);
    }

    bst_init(tree);
    // !TODO

    while (*input != '\0')
    {
        if (*input >= 'A' && *input <= 'Z')
        {
            *input += 32;
        }

        if ((*input < 'a' || *input > 'z') && *input != ' ')
        {
            *input = '_';
        }

        bst_node_content_t *content;
        if (bst_search(*tree, *input, &content))
        {
            *content = __create_integer_content(*((int *)(content->value)) + 1);
        }
        else
        {
            *content = __create_integer_content(1);
            bst_insert(tree, *input, *content);
        }

        input++;
    }
}
