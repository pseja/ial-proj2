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

// vlastní implementace strLen, protože nemůžu použít knihovny
int __strLen(char *str)
{
    if (str == NULL)
    {
        return 0;
    }

    char *str_copy = str;
    int length = 0;

    while (*str_copy != '\0')
    {
        str_copy++;
        length++;
    }

    return length;
}

// vlastní implementace strDup, protože nemůžu použít knihovny
char *__strDup(char *str)
{
    if (str == NULL)
    {
        return NULL;
    }

    char *result = malloc(__strLen(str) + 1);
    if (result == NULL)
    {
        return NULL;
    }

    char *ptr = result;
    while (*str != '\0')
    {
        *ptr = *str;
        ptr++;
        str++;
    }
    *ptr = '\0';

    return result;
}

void letter_count(bst_node_t **tree, char *input)
{
    if (input == NULL)
    {
        return;
    }

    // inicializace stromu, nekontroluju nic, věřím, že mi sem nedají nějakej bordel
    bst_init(tree);

    // zkopčím vstup, abych s ním mohl pracovat (tohle je potřeba, protože přičítám 32, abych předělal velký písmena na
    // malý)
    char *input_copy = __strDup(input);
    if (input_copy == NULL)
    {
        return;
    }
    char *input_copy_start = input_copy;

    // procházím vstup dokud nejsem na konci
    while (*input_copy != '\0')
    {
        // dívám se, jestli nemusím dávat char tolower
        if (*input_copy >= 'A' && *input_copy <= 'Z')
        {
            *input_copy += 32;
        }

        // divam se jestli není char mimo rozsah, kterej je v zadání
        if ((*input_copy < 'a' || *input_copy > 'z') && *input_copy != ' ')
        {
            *input_copy = '_';
        }

        bst_node_content_t *content;
        if (bst_search(*tree, *input_copy, &content))
        {
            // pokud už znak v stromu je, tak zvýším hodnotu
            *(int *)(content->value) += 1;
        }
        else
        {
            // vytvořím nový content a vložím ho do stromu
            bst_node_content_t new_content = __create_integer_content(1);
            bst_insert(tree, *input_copy, new_content);
        }

        // posunu se na další char
        input_copy++;
    }

    // uvolnim kopii vstupu
    free(input_copy_start);
}
