/*
 * Binární vyhledávací strom — iterativní varianta
 *
 * S využitím datových typů ze souboru btree.h, zásobníku ze souboru stack.h
 * a připravených koster funkcí implementujte binární vyhledávací
 * strom bez použití rekurze.
 */

#include "../btree.h"
#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * Inicializace stromu.
 *
 * Uživatel musí zajistit, že inicializace se nebude opakovaně volat nad
 * inicializovaným stromem. V opačném případě může dojít k úniku paměti (memory
 * leak). Protože neinicializovaný ukazatel má nedefinovanou hodnotu, není
 * možné toto detekovat ve funkci.
 */
void bst_init(bst_node_t **tree)
{
    *tree = NULL;
}

/*
 * Vyhledání uzlu v stromu.
 *
 * V případě úspěchu vrátí funkce hodnotu true a do proměnné value zapíše
 * ukazatel na obsah daného uzlu. V opačném případě funkce vrátí hodnotu false a proměnná
 * value zůstává nezměněná.
 *
 * Funkci implementujte iterativně bez použité vlastních pomocných funkcí.
 */
bool bst_search(bst_node_t *tree, char key, bst_node_content_t **value)
{
    // procházíme strom dokud nedojdu na konec nějakýho podstromu
    while (tree != NULL)
    {
        // pokud je klíč menší jak klíč v uzlu, tak jdu hledat do levýho podstromu
        if (key < tree->key)
        {
            tree = tree->left;
        }
        // pokud je klíč větší jak klíč v uzlu, tak jdu hledat do pravýho podstromu
        else if (key > tree->key)
        {
            tree = tree->right;
        }
        // pokud je klíč stejnej jak klíč v uzlu, tak jsem našel uzel, kterej hledám a vrátím přes value hodnotu toho uzlu a true
        else
        {
            *value = &tree->content;
            return true;
        }
    }

    return false;
}

/*
 * Vložení uzlu do stromu.
 *
 * Pokud uzel se zadaným klíče už ve stromu existuje, nahraďte jeho hodnotu.
 * Jinak vložte nový listový uzel.
 *
 * Výsledný strom musí splňovat podmínku vyhledávacího stromu — levý podstrom
 * uzlu obsahuje jenom menší klíče, pravý větší.
 *
 * Funkci implementujte iterativně bez použití vlastních pomocných funkcí.
 */
void bst_insert(bst_node_t **tree, char key, bst_node_content_t value)
{
    // procházíme strom dokud nedojdu na konec nějakýho podstromu
    bst_node_t *current = *tree;
    bst_node_t *parent = NULL;
    while (current != NULL)
    {
        parent = current;
        // pokud je klíč menší jak klíč v uzlu, tak jdu hledat do levýho podstromu
        if (key < current->key)
        {
            current = current->left;
        }
        // pokud je klíč větší jak klíč v uzlu, tak jdu hledat do pravýho podstromu
        else if (key > current->key)
        {
            current = current->right;
        }
        // pokud je klíč stejnej jak klíč v uzlu, tak jsem našel uzel, kterej hledám a přepíšu jeho hodnotu
        else
        {
            if (current->content.value != NULL)
            {
                free(current->content.value);
            }
            current->content = value;
            return;
        }
    }

    // pokud jsem nenašel uzel s matchujícím klíčem, tak vytvořím nový uzel
    bst_node_t *new = (bst_node_t *)malloc(sizeof(bst_node_t));
    if (new == NULL)
    {
        return;
    }

    new->left = NULL;
    new->right = NULL;
    new->key = key;
    new->content = value;

    if (parent == NULL)
    {
        *tree = new;
    }
    else if (key < parent->key)
    {
        parent->left = new;
    }
    else
    {
        parent->right = new;
    }
}

/*
 * Pomocná funkce která nahradí uzel nejpravějším potomkem.
 *
 * Klíč a hodnota uzlu target budou nahrazené klíčem a hodnotou nejpravějšího
 * uzlu podstromu tree. Nejpravější potomek bude odstraněný. Funkce korektně
 * uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkce předpokládá, že hodnota tree není NULL.
 *
 * Tato pomocná funkce bude využita při implementaci funkce bst_delete.
 *
 * Funkci implementujte iterativně bez použití vlastních pomocných funkcí.
 */
void bst_replace_by_rightmost(bst_node_t *target, bst_node_t **tree)
{
    if (*tree == NULL || target == NULL)
    {
        return;
    }
    
    // procházíme strom dokud nedojdu na konec nějakýho podstromu
    while ((*tree)->right != NULL)
    {
        tree = &(*tree)->right;
    }

    // jak už nemám kam dál jít, tak jsem na nejpravějším uzlu
    target->key = (*tree)->key;
    if (target->content.value != NULL)
    {
        free(target->content.value);
    }
    target->content = (*tree)->content;

    // odstranění nejpravějšího potomka
    free(*tree);
    *tree = NULL;
}

/*
 * Odstranění uzlu ze stromu.
 *
 * Pokud uzel se zadaným klíčem neexistuje, funkce nic nedělá.
 * Pokud má odstraněný uzel jeden podstrom, zdědí ho rodič odstraněného uzlu.
 * Pokud má odstraněný uzel oba podstromy, je nahrazený nejpravějším uzlem
 * levého podstromu. Nejpravější uzel nemusí být listem.
 *
 * Funkce korektně uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkci implementujte iterativně pomocí bst_replace_by_rightmost a bez
 * použití vlastních pomocných funkcí.
 */
void bst_delete(bst_node_t **tree, char key)
{
    if (*tree == NULL)
    {
        return;
    }

    // procházíme strom dokud nenajdu uzel s matchujícím klíčem
    bst_node_t *current = *tree;
    bst_node_t *parent = NULL;
    while (current != NULL)
    {
        // pokud je klíč menší jak klíč stromu, tak jdu mazat do levého podstromu
        if (key < current->key)
        {
            parent = current;
            current = current->left;
        }
        // pokud je klíč větší jak klíč stromu, tak jdu mazat do pravého podstromu
        else if (key > current->key)
        {
            parent = current;
            current = current->right;
        }
        // pokud je klíč stejnej jak klíč stromu, tak jsem našel uzel, kterej hledám a breaknu z whilu ven
        else
        {
            break;
        }
    }

    // pokud jsem nenašel uzel s matchujícím klíčem, tak nic nedělám
    if (current == NULL)
    {
        return;
    }

    // pokud jsme se dostali sem, tak máme uzel s matchujícím klíčem

    // pokud nemá strom žádný podstrom, tak ho smažem a neřešíme, musím ale přepojit rodiče
    if (current->left == NULL && current->right == NULL)
    {
        if (parent->left == current)
        {
            parent->left = NULL;
        }
        else
        {
            parent->right = NULL;
        }

        if (current->content.value != NULL)
        {
            free(current->content.value);
        }
        free(current);
        current = NULL;
        return;
    }

    // pokud nemá strom levý podstrom, ale má pravý, tak smažem a přepojíme doprava
    if (current->left == NULL && current->right)
    {
        if (parent->left == current)
        {
            parent->left = current->right;
        }
        else
        {
            parent->right = current->right;
        }

        if (current->content.value != NULL)
        {
            free(current->content.value);
        }
        free(current);
        current = NULL;
        return;
    }

    // pokud nemá strom pravý podstrom, ale má levý, tak smažem a přepojíme doleva
    if (current->right == NULL && current->left)
    {
        if (parent->left == current)
        {
            parent->left = current->left;
        }
        else
        {
            parent->right = current->left;
        }

        if (current->content.value != NULL)
        {
            free(current->content.value);
        }
        free(current);
        current = NULL;
        return;
    }

    // pokud má strom oba podstromy, tak na to zavolám pomocnou funkci
    bst_replace_by_rightmost(current, &current->left);
}

/*
 * Zrušení celého stromu.
 *
 * Po zrušení se celý strom bude nacházet ve stejném stavu jako po
 * inicializaci. Funkce korektně uvolní všechny alokované zdroje rušených
 * uzlů.
 *
 * Funkci implementujte iterativně s pomocí zásobníku a bez použití
 * vlastních pomocných funkcí.
 */
void bst_dispose(bst_node_t **tree)
{
    if (*tree == NULL)
    {
        return;
    }

    stack_bst_t to_visit;
    stack_bst_init(&to_visit);

    // přidám kořen na stack
    stack_bst_push(&to_visit, *tree);
    // dokud neprojdu všechno, tak procházím a mažu postupně
    while (!stack_bst_empty(&to_visit))
    {
        // vezmu si horní uzel ze stacku
        bst_node_t *current = stack_bst_top(&to_visit);
        // a vyhodím ho pryč
        stack_bst_pop(&to_visit);

        // pokud pravej podstrom existuje, tak ho šoupnu na stack
        if (current->right != NULL)
        {
            stack_bst_push(&to_visit, current->right);
        }

        // pokud levej podstrom existuje, tak ho šoupnu na stack
        if (current->left != NULL)
        {
            stack_bst_push(&to_visit, current->left);
        }

        // vymažu uzel
        if (current->content.value != NULL)
        {
            free(current->content.value);
        }
        free(current);
        current = NULL;
    }

    // po tom co uvolním celej strom, tak ho nastavím do původního stavu
    *tree = NULL;
}

/*
 * Pomocná funkce pro iterativní preorder.
 *
 * Prochází po levé větvi k nejlevějšímu uzlu podstromu.
 * Nad zpracovanými uzly zavolá bst_add_node_to_items a uloží je do zásobníku uzlů.
 *
 * Funkci implementujte iterativně s pomocí zásobníku a bez použití
 * vlastních pomocných funkcí.
 */
void bst_leftmost_preorder(bst_node_t *tree, stack_bst_t *to_visit, bst_items_t *items)
{
    if (tree == NULL || to_visit == NULL || items == NULL)
    {
        return;
    }

    // procházíme strom dokud nedojdu na konec levýho podstromu
    bst_node_t *current = tree;
    while (current != NULL)
    {
        // zavolám funkci pro přidání uzlu do items
        bst_add_node_to_items(current, items);

        // uložím uzel do stacku
        stack_bst_push(to_visit, current);

        current = current->left;
    }
}

/*
 * Preorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte iterativně pomocí funkce bst_leftmost_preorder a
 * zásobníku uzlů a bez použití vlastních pomocných funkcí.
 */
void bst_preorder(bst_node_t *tree, bst_items_t *items)
{
    if (tree == NULL || items == NULL)
    {
        return;
    }

    // inicializuju stack
    stack_bst_t to_visit;
    stack_bst_init(&to_visit);

    // prolezu levej podstrom
    bst_leftmost_preorder(tree, &to_visit, items);

    // procházím podstromy ve stacku dokud není prázdný
    while (!stack_bst_empty(&to_visit))
    {
        // vezmu si horní uzel ze stacku
        bst_node_t *current = stack_bst_top(&to_visit);
        // a vyhodím ho pryč
        stack_bst_pop(&to_visit);

        // jdu prolézt pravej podstrom
        bst_leftmost_preorder(current->right, &to_visit, items);
    }
}

/*
 * Pomocná funkce pro iterativní inorder.
 *
 * Prochází po levé větvi k nejlevějšímu uzlu podstromu a ukládá uzly do
 * zásobníku uzlů.
 *
 * Funkci implementujte iterativně s pomocí zásobníku a bez použití
 * vlastních pomocných funkcí.
 */
void bst_leftmost_inorder(bst_node_t *tree, stack_bst_t *to_visit)
{
    if (tree == NULL || to_visit == NULL)
    {
        return;
    }

    // procházíme strom dokud nedojdu na konec levýho podstromu
    bst_node_t *current = tree;
    while (current != NULL)
    {
        // uložím uzel do stacku
        stack_bst_push(to_visit, current);

        current = current->left;
    }
}

/*
 * Inorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte iterativně pomocí funkce bst_leftmost_inorder a
 * zásobníku uzlů a bez použití vlastních pomocných funkcí.
 */
void bst_inorder(bst_node_t *tree, bst_items_t *items)
{
    if (tree == NULL || items == NULL)
    {
        return;
    }

    // inicializuju stack
    stack_bst_t to_visit;
    stack_bst_init(&to_visit);

    // prolezu levej podstrom
    bst_leftmost_inorder(tree, &to_visit);

    // procházím podstromy ve stacku dokud není prázdný
    while (!stack_bst_empty(&to_visit))
    {
        // vezmu si horní uzel ze stacku
        bst_node_t *current = stack_bst_top(&to_visit);
        // a vyhodím ho pryč
        stack_bst_pop(&to_visit);

        // přidám uzel do items
        bst_add_node_to_items(current, items);

        // jdu prolézt pravej podstrom
        bst_leftmost_inorder(current->right, &to_visit);
    }
}

/*
 * Pomocná funkce pro iterativní postorder.
 *
 * Prochází po levé větvi k nejlevějšímu uzlu podstromu a ukládá uzly do
 * zásobníku uzlů. Do zásobníku bool hodnot ukládá informaci, že uzel
 * byl navštíven poprvé.
 *
 * Funkci implementujte iterativně pomocí zásobníku uzlů a bool hodnot a bez použití
 * vlastních pomocných funkcí.
 */
void bst_leftmost_postorder(bst_node_t *tree, stack_bst_t *to_visit,
                            stack_bool_t *first_visit)
{
    if (tree == NULL || to_visit == NULL || first_visit == NULL)
    {
        return;
    }

    // procházíme strom dokud nedojdu na konec levýho podstromu
    bst_node_t *current = tree;
    while (current != NULL)
    {
        // uložím uzel do stacku
        stack_bst_push(to_visit, current);

        // uložím bool hodnotu do stacku
        stack_bool_push(first_visit, true);

        current = current->left;
    }
}

/*
 * Postorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte iterativně pomocí funkce bst_leftmost_postorder a
 * zásobníku uzlů a bool hodnot a bez použití vlastních pomocných funkcí.
 */
void bst_postorder(bst_node_t *tree, bst_items_t *items)
{
    if (tree == NULL || items == NULL)
    {
        return;
    }

    // inicializuju stacky
    stack_bst_t to_visit;
    stack_bst_init(&to_visit);
    stack_bool_t first_visit;
    stack_bool_init(&first_visit);

    // prolezu levej podstrom
    bst_leftmost_postorder(tree, &to_visit, &first_visit);

    // procházím podstromy ve stacku dokud není prázdný
    while (!stack_bst_empty(&to_visit))
    {
        // vezmu si horní uzel ze stacku
        bst_node_t *current = stack_bst_top(&to_visit);

        // zjistím, jestli přicházím zleva nebo zprava
        bool from_left = stack_bool_top(&first_visit);
        stack_bool_pop(&first_visit);

        // jestli zleva, tak půjdu doprava
        if (from_left)
        {
            // přidám false na stack
            stack_bool_push(&first_visit, false);

            // prolezu pravý podstrom
            bst_leftmost_postorder(current->right, &to_visit, &first_visit);
        }
        // jestli zprava, tak odstraním a zpracuju uzel
        else
        {
            // vyhoď uzel ze stacku
            stack_bst_pop(&to_visit);

            // přidej uzel do items
            bst_add_node_to_items(current, items);
        }
    }
}
