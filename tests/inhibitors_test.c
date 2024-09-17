/*
** EPITECH PROJECT, 2024
** unit tests
** File description:
** tests for inhibitors functions
*/

#include <criterion/criterion.h>
#include "../include/my.h"

Test(test_extract, extract_between_inhibitors)
{
    char str[] = "je ne suis 'pas le seul'";

    extract(str, '\'', '\'');
}

Test(test_str_to_word_array1, split_str_with_place_for_inhibitors)
{
    char str1[] = "je ne suis 'pas le seul'";
    char str2[] = "je ne suis 'pas le seul";
    char str3[] = "je ne suis 'pas le seul' ici \"donc tais toi\" sinon `oust`";
    char str4[] = "je ne suis p'as le seu'l ici d\"onc tais toi\" sinon o`ust`";

    my_str_to_word_array1(str1, ' ', ' ');
    my_str_to_word_array1(str2, ' ', ' ');
    my_str_to_word_array1(str3, ' ', ' ');
    my_str_to_word_array1(str4, ' ', ' ');
}

Test(test_other_functions, cleaner_split_str)
{
    char str[] = "je   ne suis\tpas le seul  ";
    char str1[] = "jenesuispasle\tseul\t";

    cleaner(str);
    split_str(str, ' ', '\t');
    split_str(str1, ' ', '\t');
}
