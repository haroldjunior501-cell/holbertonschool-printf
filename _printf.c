#include "main.h"

/**
 * print_char - prints a character
 * @args: list of arguments
 *
 * Return: number of printed characters
 */
int print_char(va_list args)
{
	char c;

	c = va_arg(args, int);
	return (write(1, &c, 1));
}

/**
 * print_string - prints a string
 * @args: list of arguments
 *
 * Return: number of printed characters
 */
int print_string(va_list args)
{
	char *str;
	int len;

	str = va_arg(args, char *);
	if (str == NULL)
		str = "(null)";

	for (len = 0; str[len] != '\0'; len++)
		;

	return (write(1, str, len));
}

/**
 * print_percent - prints a percent sign
 *
 * Return: number of printed characters
 */
int print_percent(void)
{
	char c;

	c = '%';
	return (write(1, &c, 1));
}

/**
 * _printf - produces output according to a format
 * @format: character string
 *
 * Return: number of printed characters
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count;

	if (format == NULL)
		return (-1);

	va_start(args, format);
	count = 0;
	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] != '%')
			count += write(1, &format[i], 1);
		else
		{
			i++;
			if (format[i] == '\0')
				return (va_end(args), -1);
			if (format[i] == 'c')
				count += print_char(args);
			else if (format[i] == 's')
				count += print_string(args);
			else if (format[i] == '%')
				count += print_percent();
			else
				count += write(1, &format[i - 1], 1) + write(1, &format[i], 1);
		}
	}
	va_end(args);
	return (count);
}
