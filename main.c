/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvolgger <mvolgger@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 23:33:49 by mvolgger          #+#    #+#             */
/*   Updated: 2025/12/15 02:37:14 by mvolgger         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <fcntl.h>

void ft_putchar(char c){
    write(1, &c, 1);
}

int ft_strlen(char *str){
    int i = 0;
    while (str[i]){
        i++;
    }
    return i;
}

void print_arr(char **arr){
    int i = 0;
    if (1){
        while (arr[i]){
            fprintf(stdout, "%s", arr[i]);
            i++;
        }
    }

}

void free_arr(char **arr, int strs){
    int i;
    i = 0;
    while (i < strs)
    {
        free(arr[i]);
        i++;
    }
    free(arr);
}

void free_int_arr(int **arr, int strs){
    int i;
    i = 0;
    while (i < strs)
    {
        free(arr[i]);
        i++;
    }
    free(arr);
}

int find_biggest(int **arr, int rows, int cols){
    int i = 0, j = 0;
    int biggie = 0;

    while (i < (rows - 1)){
        while (j < (cols - 1)){
            if (arr[i][j] > biggie)
                biggie = arr[i][j];
            j++;
        }
        j = 0;
        i++;
    }
    return biggie;
}

int is_in_bounds(int i, int j, int x, int y, int biggie){
    if ((i >= y - biggie + 1 && i <= y) && (j >= x - biggie + 1 && j <= x))
        return 1;
    return 0;
}

void print_int_arr(int **arr, int rows, int cols, char a, char b, char c){
    int biggie = find_biggest(arr, rows, cols);
    int found = 0;
    int i = 0, j = 0;
    int x = 0, y = 0;

    while (y < (rows - 1)){
        while (x < (cols - 1)){
            if (arr[y][x] == biggie){
                found = 1;
                break;
            }
            x++;
        }
        if (found)
            break;
        x = 0;
        y++;
    }

    while (i < (rows - 1)){
        while (j < (cols - 1)){
            if (is_in_bounds(i, j, x, y, biggie)){
                
                fprintf(stdout, "%c", c);
            }
            else if (arr[i][j] == 0)
                fprintf(stdout, "%c", b);
            else
                fprintf(stdout, "%c", a);
            j++;
        }
        fprintf(stdout, "\n");
        j = 0;
        i++;
    }
}

int fill_arr(char **arr, FILE *fp, int rows){
    int i = 0;
    int j = 0;
    int first_strlen;
    char *line = NULL;
    size_t len = 0;

    while (i < rows){
        if (getline(&line, &len, fp) == -1)
            return (free(line)), free_arr(arr, i), 1;
        if (i == 0)
            first_strlen = ft_strlen(line);
        if (ft_strlen(line) != first_strlen)
            return (fprintf(stdout, "map error\n"), free(line), free_arr(arr, i), -1);
        arr[i] = malloc(sizeof(char) * first_strlen + 1);
        if (!arr[i])
            return (free(line), free_arr(arr, i), 1);
        while (j < first_strlen){
            arr[i][j] = line[j];
            j++;
        }
        arr[i][j] = '\0';
        j = 0;
        i++;
    }
    free(line);
    return 0;
}

int are_characters_printable(char a, char b, char c){
    if (!(a >= 32 && a <= 126))
        return 1;
    if (!(b >= 32 && b <= 126))
        return 1;
    if (!(c >= 32 && c <= 126))
        return 1;
    return 0;
}

int is_bad_char(char comp, char a, char b){
    if (comp != a  && comp != b  && comp != '\n'){
        return 1;
    }
    return 0;
}

int get_smallest_neighbour(int **arr, int y, int x){
    int smallest_neighbour;
    if (y == 0 || x == 0)
        return 0;
    else{
        smallest_neighbour = arr[y][x - 1];
        if (arr[y - 1][x] < smallest_neighbour)
            smallest_neighbour = arr[y - 1][x];
        if (arr[y - 1][x - 1] < smallest_neighbour)
            smallest_neighbour = arr[y - 1][x - 1];
    }
    if (smallest_neighbour == 0)
        return 0;
    return smallest_neighbour;
}

int translate_arr(char **arr, int **trans_arr, char a, char b, char c){
    int i = 0, j = 0;
    int len = ft_strlen(arr[i]);
    int sum = 0;
    while (arr[i]){
        
        trans_arr[i] = malloc(sizeof(int) * (len));
        if (!trans_arr[i])
            return (free_int_arr(trans_arr, i), 1);
        while (arr[i][j]){
            if (arr[i][j] == '\n')
                break;
            if (is_bad_char(arr[i][j], a, b))
                return (free_int_arr(trans_arr, i), 1);
            if (arr[i][j] == b)
                trans_arr[i][j] = 0;
            else if (i == 0 || j == 0)
                    trans_arr[i][j] = 1;
            else{
                sum = get_smallest_neighbour(trans_arr, i, j) + 1;
                trans_arr[i][j] = sum;
            }
            j++;
        }
        j = 0;
        i++;
    }
    if (c == 'p')
        return 1;
    return 0;
}

int main(int argc, char **argv){
    if (argc != 2)
        return 1;

    FILE *fp;
    fp = fopen(argv[1], "r");
    if (!fp)
        return 1;
    
    char *line = NULL;
    size_t len = 0;
    int rows;
    char empty, obstacle, full;
    if (getline(&line, &len, fp) == -1)
        return (free(line), fclose(fp), 1);
    if (sscanf(line, "%d %c %c %c ", &rows, &empty, &obstacle, &full) != 4)
        return (fprintf(stdout, "map error\n"), free(line), fclose(fp), 1);
    free(line);
    if (empty == obstacle || empty == full || obstacle == full || are_characters_printable(empty, obstacle, full))
        return (fprintf(stdout, "map error\n"), fclose(fp), 1);
    printf("%d %c %c %c\n", rows, empty, obstacle, full);

    char **arr;
    arr = malloc(sizeof(char *) * (rows + 1));
    arr[rows] = NULL;      
    if (fill_arr(arr, fp, rows))
        return (fclose(fp), 1);

    fclose(fp);
    int **trans_arr;
    trans_arr = malloc(sizeof(int *) * (rows + 1));
    trans_arr[rows] = NULL;
    if (translate_arr(arr, trans_arr, empty, obstacle, full))
        return (free_arr(arr, rows), 1);
    print_int_arr(trans_arr, rows, ft_strlen(arr[0]), empty, obstacle, full);
    free_arr(arr, rows);
    free_int_arr(trans_arr, rows);
    return 0;
}
