/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eprocure <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 09:28:29 by eprocure          #+#    #+#             */
/*   Updated: 2025/11/13 11:09:28 by eprocure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftprintf.h"

void	ft_gps(va_list va, char *str, size_t *counter)
{
	if (*str == 'c')
		ft_putchar_pf(va_arg(va, int), counter);
	else if (*str == 's')
		ft_putstr_pf(va_arg(va, char *), counter);
	else if (*str == 'p')
		ft_putptr_pf(va_arg(va, void *), counter);
	else if (*str == 'i' || *str == 'd')
		ft_putnbr_pf(va_arg(va, int), counter);
	else if (*str == 'u')
		ft_putuint_pf(va_arg(va, unsigned int), counter);
	else if (*str == 'x' || *str == 'X')
	{
		if (*str == 'x')
			ft_puthex_pf(va_arg(va, unsigned int), counter, HEX_LOW_BASE);
		else
			ft_puthex_pf(va_arg(va, unsigned int), counter, HEX_UPP_BASE);
	}
	else if (*str == '%')
		ft_putchar_pf(*str, counter);
}

int	ft_printf(char const *str, ...)
{
	va_list		va;
	size_t		counter;

	if (!str)
		return (0);
	counter = 0;
	va_start(va, str);
	while (*str)
	{
		if (*str == '%')
		{
			str++;
			if (*str)
				ft_gps(va, (char *)str, &counter);
			else
			ft_putchar_pf(%, &counter);
		}
		else
			ft_putchar_pf(*str, &counter);
		if (*str)
			str++;
	}
	va_end(va);
	return (counter);
}
/*
#include <stdio.h>

int main(void)
{
    int     ret1, ret2;
    char    c = 'A';
    char    *str = "Hello, printf!";
    void    *ptr = str;
	
    int     d = -42;
    int     i = 12345;
    unsigned int u = 4294967295;
    unsigned int x = 3735928559;
	int a, b;
	void *ptr2 = (void *)0x1234abcd;

    printf("=== FT_PRINTF TESTS ===\n\n");

    // %c
    ft_printf("--Test caractere--\n");
    ret1 = ft_printf("ft_printf: c = %c\n", c);
    ret2 = printf("printf   : c = %c\n", c);
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

    // %s
    ft_printf("--Test chaine--\n");
    ret1 = ft_printf("ft_printf: s = %s\n", str);
    ret2 = printf("printf   : s = %s\n", str);
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

	// %s
    ft_printf("--Test chaine nulle--\n");
    ret1 = ft_printf("ft_printf: s = %s\n", NULL);
    ret2 = printf("printf   : s = %s\n", NULL);
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

    // %p
    ft_printf("--Test pointeur--\n");
    ret1 = ft_printf("ft_printf: p = %p\n", ptr);
    ret2 = printf("printf   : p = %p\n", ptr);
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

	ft_printf("--Test p = -1--\n");
    ret1 = ft_printf("ft_printf: p = %p\n", -1);
    ret2 = printf("printf   : p = %p\n", -1);
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

    // %d
    ft_printf("--Test decimal--\n");
    ret1 = ft_printf("ft_printf: d = %d\n", d);
    ret2 = printf("printf   : d = %d\n", d);
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

    // %i
    ft_printf("--Test entier--\n");
    ret1 = ft_printf("ft_printf: i = %i\n", i);
    ret2 = printf("printf   : i = %i\n", i);
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

	 ft_printf("--Test Int Min--\n");
    ret1 = ft_printf("ft_printf: i = %i\n", -2147483648);
    ret2 = printf("printf   : i = %i\n", -2147483648);
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

	 ft_printf("--Test Int Max--\n");
    ret1 = ft_printf("ft_printf: i = %i\n", 2147483647);
    ret2 = printf("printf   : i = %i\n", 2147483647);
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

    // %u
    ft_printf("--Test non signe--\n");
    ret1 = ft_printf("ft_printf: u = %u\n", u);
    ret2 = printf("printf   : u = %u\n", u);
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

    // %x
    ft_printf("--Test hexadecimal minuscule--\n");
    ret1 = ft_printf("ft_printf: x = %x\n", x);
    ret2 = printf("printf   : x = %x\n", x);
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

    // %X
    ft_printf("--Test hexadecimal majuscule--\n");
    ret1 = ft_printf("ft_printf: X = %X\n", x);
    ret2 = printf("printf   : X = %X\n", x);
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

    // %%
    ft_printf("--Test pourcentage--\n");
    ret1 = ft_printf("ft_printf: %%\n");
    ret2 = printf("printf   : %%\n");
    printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

	// --- Test combiné avec tout ---
	ft_printf("--Test combine--\n");
	a = ft_printf("ft_printf: [%c] [%s] [%p] [%d] [%i] [%u] [%x] [%X] [%%]\n",
		'A', "test", ptr2, -42, 42, 424242, 0xdeadbeef, 0xBEEF);
	b = printf("printf   : [%c] [%s] [%p] [%d] [%i] [%u] [%x] [%X] [%%]\n",
		'A', "test", ptr2, -42, 42, 424242, 0xdeadbeef, 0xBEEF);
	printf("return ft_printf = %d | return printf = %d\n\n", a, b);

	ft_printf("--Test file descriptor fermé--\n");
	int saved_stdout = dup(1);
	close(1);

	ret1 = ft_printf("Test\n");
	ret2 = printf("Test\n");
	dup2(saved_stdout, 1);
	close(saved_stdout);

	ft_printf("return ft_printf = %d | return printf = %d\n\n", ret1, ret2);

	ft_printf("--Test %% inexistant--\n");
    ret1 = ft_printf("ft_printf: c = %jjj\n");
    ret2 = printf("printf   : c = %jjj\n");
    printf("return ft_printf = %d | return printf = %d\n", ret1, ret2);

	
	return (0);
}*/
