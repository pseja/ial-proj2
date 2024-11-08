/*
 * Tabulka s rozptýlenými položkami
 *
 * S využitím datových typů ze souboru hashtable.h a připravených koster
 * funkcí implementujte tabulku s rozptýlenými položkami s explicitně
 * zretězenými synonymy.
 *
 * Při implementaci uvažujte velikost tabulky HT_SIZE.
 */

#include "hashtable.h"
#include <stdlib.h>
#include <string.h>

int HT_SIZE = MAX_HT_SIZE;

/*
 * Rozptylovací funkce která přidělí zadanému klíči index z intervalu
 * <0,HT_SIZE-1>. Ideální rozptylovací funkce by měla rozprostírat klíče
 * rovnoměrně po všech indexech. Zamyslete sa nad kvalitou zvolené funkce.
 */
int get_hash(char *key)
{
    int result = 1;
    int length = strlen(key);
    for (int i = 0; i < length; i++)
    {
        result += key[i];
    }
    return (result % HT_SIZE);
}

/*
 * Inicializace tabulky — zavolá sa před prvním použitím tabulky.
 */
void ht_init(ht_table_t *table)
{
    if (table == NULL)
    {
        table = (ht_table_t *)malloc(sizeof(ht_table_t));
    }

    for (int i = 0; i < HT_SIZE; i++)
    {
        (*table)[i] = NULL;
    }
}

/*
 * Vyhledání prvku v tabulce.
 *
 * V případě úspěchu vrací ukazatel na nalezený prvek; v opačném případě vrací
 * hodnotu NULL.
 */
ht_item_t *ht_search(ht_table_t *table, char *key)
{
    if (table == NULL || key == NULL)
    {
        return NULL;
    }

    int index = get_hash(key);
    ht_item_t *item = (*table)[index];
    while (item != NULL)
    {
        if (strcmp(item->key, key) == 0)
        {
            return item;
        }

        item = item->next;
    }

    return NULL;
}

/*
 * Vložení nového prvku do tabulky.
 *
 * Pokud prvek s daným klíčem už v tabulce existuje, nahraďte jeho hodnotu.
 *
 * Při implementaci využijte funkci ht_search. Pri vkládání prvku do seznamu
 * synonym zvolte nejefektivnější možnost a vložte prvek na začátek seznamu.
 */
void ht_insert(ht_table_t *table, char *key, float value)
{
    if (table == NULL || key == NULL)
    {
        return;
    }

    ht_item_t *item = ht_search(table, key);
    if (item != NULL)
    {
        item->value = value;
        return;
    }

    int index = get_hash(key);
    item = (ht_item_t *)malloc(sizeof(ht_item_t));
    if (item == NULL)
    {
        return;
    }
    item->key = key;
    item->value = value;
    item->next = (*table)[index];
    (*table)[index] = item;
}

/*
 * Získání hodnoty z tabulky.
 *
 * V případě úspěchu vrací funkce ukazatel na hodnotu prvku, v opačném
 * případě hodnotu NULL.
 *
 * Při implementaci využijte funkci ht_search.
 */
float *ht_get(ht_table_t *table, char *key)
{
    if (table == NULL || key == NULL)
    {
        return NULL;
    }

    ht_item_t *item = ht_search(table, key);
    if (item == NULL)
    {
        return NULL;
    }

    return &item->value;
}

/*
 * Smazání prvku z tabulky.
 *
 * Funkce korektně uvolní všechny alokované zdroje přiřazené k danému prvku.
 * Pokud prvek neexistuje, funkce nedělá nic.
 *
 * Při implementaci NEPOUŽÍVEJTE funkci ht_search.
 */
void ht_delete(ht_table_t *table, char *key)
{
    if (table == NULL || key == NULL)
    {
        return;
    }

    int index = get_hash(key);
    ht_item_t *item_current = (*table)[index];
    ht_item_t *item_previous = NULL;
    while (item_current != NULL)
    {
        if (strcmp(item_current->key, key) == 0)
        {
            if (item_previous == NULL)
            {
                (*table)[index] = item_current->next;
            }
            else
            {
                item_previous->next = item_current->next;
            }
            free(item_current);
            return;
        }

        item_previous = item_current;
        item_current = item_current->next;
    }
}

/*
 * Smazání všech prvků z tabulky.
 *
 * Funkce korektně uvolní všechny alokované zdroje a uvede tabulku do stavu po
 * inicializaci.
 */
void ht_delete_all(ht_table_t *table)
{
    if (table == NULL)
    {
        return;
    }

    for (int i = 0; i < HT_SIZE; i++)
    {
        ht_item_t *item_current = (*table)[i];
        while (item_current != NULL)
        {
            ht_item_t *item_next = item_current->next;
            free(item_current);
            item_current = item_next;
        }
        (*table)[i] = NULL;
    }
}
