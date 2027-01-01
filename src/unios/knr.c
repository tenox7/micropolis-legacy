/* knr.c - ANSI C function heads to K&R ones, for a cc from before ANSI C
 * (see ../mkunios):  cpp file.c | knr >file.i
 *
 *	int f(int a, char *b) {		int f(a, b) int a; char *b; {
 *	int f(int a, char *b);		int f();
 *	const void *p;			char *p;
 *
 * It looks only at what is outside of { }. K&R heads stay as they are. */
#include <stdio.h>
#include <ctype.h>
char *malloc(), *realloc();

static char *b;		/* the whole file */
static int n;
#define IDCH(c) (isalnum(c) || (c) == '_')

static void put(s, e) int s, e;
{
	while (s < e)
		putchar(b[s++]);
}

/* the place after the string, or after the character, at i */
static int skip(i) int i;
{
	int q = b[i++];

	while (i < n && b[i] != q)
		i += b[i] == '\\' ? 2 : 1;
	return i + 1;
}

/* the place after the } for the { at i */
static int block(i) int i;
{
	int d = 0;

	while (i < n) {
		if (b[i] == '"' || b[i] == '\'') {
			i = skip(i);
			continue;
		}
		if (b[i] == '{')
			++d;
		if (b[i++] == '}' && --d == 0)
			break;
	}
	return i;
}

static int blank(i) int i;
{
	while (i < n && isspace(b[i]))
		++i;
	return i;
}

static int word(s, e, w) int s, e; char *w;
{
	return e - s == strlen(w) && !strncmp(b + s, w, e - s);
}

/* the name that the parameter from s to e declares, or its type's name:
 * *l is its length. Returns 1 when there is more than the name */
static int param(s, e, p, l) int s, e, *p, *l;
{
	int i, d = 0;

	*p = *l = 0;
	s = blank(s);
	while (e > s && isspace(b[e - 1]))
		--e;
	for (i = s; i < e; ++i) {
		if (b[i] == '[')
			break;
		if (b[i] == '(')
			++d;
		if (b[i] == ')' && d)		/* int (*name)(...) */
			break;
		if (IDCH(b[i])) {
			*p = i;
			while (i < e && IDCH(b[i]))
				++i;
			*l = i-- - *p;
		}
	}
	return *p != s || *l != e - s;
}

/* the head from s to i, with its parameters from lp to rp */
static void head(s, lp, rp) int s, lp, rp;
{
	int pass, i, j, d, p, l, ansi = 0, first;

	p = blank(lp + 1);
	if (!strncmp(b + p, "void", 4) && blank(p + 4) == rp) {
		put(s, lp);
		printf("() ");
		return;
	}
	if (p == rp) {
		put(s, rp + 1);
		return;
	}
	for (pass = 0; pass < 3; ++pass) {	/* look, names, types */
		if (pass == 1) {
			if (!ansi) {
				put(s, rp + 1);
				return;
			}
			put(s, lp + 1);
		}
		if (pass == 2)
			printf(")");
		first = 1;
		for (i = j = lp + 1, d = 0; j <= rp; ++j) {
			if (j < rp && b[j] == '(')
				++d;
			if (j < rp && b[j] == ')')
				--d;
			if (d || j < rp && b[j] != ',')
				continue;
			if (param(i, j, &p, &l))
				ansi = 1;
			if (!l) {			/* ... */
				i = j + 1;
				continue;
			}
			if (pass == 1) {
				if (!first)
					printf(", ");
				put(p, p + l);
			}
			if (pass == 2) {
				printf(" ");
				put(blank(i), j);
				printf(";");
			}
			first = 0;
			i = j + 1;
		}
	}
	printf(" ");
}

int main()
{
	int c, size = 100000, i, s, d, lp, rp, eq, last;

	b = malloc(size);
	while ((c = getchar()) != EOF) {
		if (n + 2 > size)
			b = realloc(b, size += 100000);
		if (!b) {
			fprintf(stderr, "knr: no memory\n");
			exit(1);
		}
		b[n++] = c;
	}
	b[n] = 0;
	for (i = 0; i < n; ++i) {		/* each word */
		if (b[i] == '"' || b[i] == '\'')
			i = skip(i) - 1;
		if (!IDCH(b[i]))
			continue;
		for (s = i; i < n && IDCH(b[i]); ++i)
			;
		if (word(s, i, "void") && b[blank(i)] == '*')
			strncpy(b + s, "char", 4);
		if (word(s, i, "const") || word(s, i, "volatile") ||
			word(s, i, "signed"))
			while (s < i)
				b[s++] = ' ';
		--i;
	}
	s = d = lp = rp = eq = last = 0;	/* last: not a blank */
	for (i = 0; i < n; ) {
		c = b[i];
		if (c == '#' && (i == 0 || b[i - 1] == '\n')) {
			/* a line for cc; in a head, without it */
			if (blank(s) == i) {
				while (i < n && b[i] != '\n')
					++i;
				put(s, i);
				s = i;
			} else
				while (i < n && b[i] != '\n')
					b[i++] = ' ';
			continue;
		}
		if (c == '"' || c == '\'') {
			i = skip(i);
			last = c;
			continue;
		}
		if (c == '(' && d++ == 0 && !eq && (IDCH(last) || last == ')'))
			lp = i, rp = 0;
		if (c == ')' && --d == 0 && lp && !rp)
			rp = i;
		if (c == '=' && !d)
			eq = 1;
		if (c == ';' && !d) {
			if (rp && blank(rp + 1) == i) {
				put(s, lp);
				printf("()");
				s = i;
			}
			put(s, ++i);
			s = i;
			lp = rp = eq = 0;
			last = c;
			continue;
		}
		if (c == '{' && !d) {
			if (rp && blank(rp + 1) == i) {
				head(s, lp, rp);
				s = i;
			}
			i = block(i);
			put(s, i);
			s = i;
			lp = rp = eq = 0;
			last = '}';
			continue;
		}
		if (!isspace(c))
			last = c;
		++i;
	}
	put(s, n);
	return 0;
}
