#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

FILE* out;

// Dont touch this unless you need to

typedef enum {
	T_F,
	T_IDENT,
	T_RPARAN, T_LPARAN,
	T_RBRACE, T_LBRACE,
	T_STRING, T_NUMBER,
	T_SEMI,
	T_TYPE,
	T_DEF,
	T_ASSIGN,
	T_PLUS, T_MINUS, T_TIMES, T_DEVIDE,
	T_COMMA,
	T_EOF
} TokenType;

typedef struct {
	char value[256];
	TokenType type;
} Token;

int pos;
char *src;

// Dont know what this dose.

Token tok(TokenType type, char *value) {
	Token t;
	t.type = type;
	strncpy(t.value, value, 255);
	t.value[255] = '\0';
	return t;
}

// Dont know what this dose.

char* getctype(char* stype) {
	if(strcmp(stype, "int") == 0) return "int";
	if(strcmp(stype, "char") == 0) return "char";
	if(strcmp(stype, "str") == 0) return "char*";
	if(strcmp(stype, "ints") == 0) return "int*";
	if(strcmp(stype, "float") == 0) return "float";
	fprintf(stderr, "Unknown type %s\n", stype);
	exit(1);
}

// Dont know what this dose.

int istype(char* stype) {
	if(strcmp(stype, "int") == 0) return 1;
	if(strcmp(stype, "char") == 0) return 1;
	if(strcmp(stype, "str") == 0) return 1;
	if(strcmp(stype, "ints") == 0) return 1;
	if(strcmp(stype, "float") == 0) return 1;
	return 0;
}

// Dont know what this dose.

Token nexttoken() {
	while (src[pos] == ' ' || src[pos] == '\t' || src[pos] == '\n')
		pos++;
	switch (src[pos]) {
		case '(': pos++; return tok(T_RPARAN, "(");
		case ')': pos++; return tok(T_LPARAN, ")");
		case '{': pos++; return tok(T_RBRACE, "{");
		case '}': pos++; return tok(T_LBRACE, "}");
		case ';': pos++; return tok(T_SEMI,   ";");
		case ',': pos++; return tok(T_COMMA,  ",");
		case '=': pos++; return tok(T_ASSIGN, "=");
		case '+': pos++; return tok(T_PLUS,   "+");
		case '-': pos++; return tok(T_MINUS,  "-");
		case '*': pos++; return tok(T_TIMES,  "*");
		case '/': pos++; return tok(T_DEVIDE, "/");
		case '\0': return tok(T_EOF, "");
	}
	if (isalpha(src[pos])) {
		int i = 0;
		char buf[256];
		while (isalpha(src[pos]) || isdigit(src[pos]) || src[pos] == '_') {
			if (i < 255) buf[i++] = src[pos];
			pos++;
		}
		buf[i] = '\0';
		if (strcmp(buf, "fn") == 0 || strcmp(buf, "func") == 0) return tok(T_F, buf);
		if (strcmp(buf, "def") == 0 || strcmp(buf, "df") == 0) return tok(T_DEF, buf);
		int type = istype(buf);
		if (type) {
			return tok(T_TYPE, buf);
		}
		return tok(T_IDENT, buf);
	}
	if (isdigit(src[pos])) {
		int i = 0;
		char buf[256];
		while (isdigit(src[pos])) {
			if (i < 255) buf[i++] = src[pos];
			pos++;
		}
		buf[i] = '\0';
		return tok(T_NUMBER, buf);
	}
	if (src[pos] == '\"') {
		int i = 0;
		char buf[256];
		pos++;
		while (src[pos] != '\"' && src[pos] != '\0') {
			if (src[pos] == '\\') {
				if (i < 254) { buf[i++] = src[pos++]; buf[i++] = src[pos++]; }
				else pos += 2;
			} else {
				if (i < 255) buf[i++] = src[pos];
				pos++;
			}
		}
		buf[i] = '\0';
		if (src[pos] == '\"') pos++;
		return tok(T_STRING, buf);
	}
	if (src[pos] == '/' && src[pos+1] != '\0' && src[pos+1] == '/') {
		while (src[pos] != '\n' && src[pos] != '\0')
			pos++;
		return nexttoken();
	}

	return tok(T_EOF, "");
}

Token current;

void advance() {
	current = nexttoken();
	fprintf(stderr, "token: %d '%s'\n", current.type, current.value);
}

int check(TokenType type) {
	return current.type == type;
}

Token expect(TokenType type) {
	if (current.type != type) {
		fprintf(stderr, "Expected token type %d, got %d.\n", type, current.type);
		exit(1);
	}
	advance();
	return current;
}

// Dont know what this dose.

void parsevar() {
	advance();
	char type[256];
	strncpy(type, current.value, 255);
	type[255] = '\0';
	advance();
	char name[256];
	strncpy(name, current.value, 255);
	name[255] = '\0';
	advance();
	char value[256] = "";
	if (check(T_ASSIGN)) {
		advance();
		strncpy(value, current.value, 255);
		value[255] = '\0';
		advance();
	}
	expect(T_SEMI);
	printf("Variable: Name: %s Type: %s Value: %s\n", name, type, value);
	if (strcmp(getctype(type), "char*") == 0) {
		fprintf(out, "\t%s %s = \"%s\";\n", getctype(type), name, value);
	} else {
		fprintf(out, "\t%s %s = %s;\n", getctype(type), name, value);
	}
}

// No idea what these do.

void parsestatement();

void parseblock() {
	expect(T_RBRACE);
	while (!check(T_LBRACE) && !check(T_EOF))
		parsestatement();
	expect(T_LBRACE);
}

void parsecondblock(char* keyword) {
	// we be freeballing
	fprintf(stderr, "DEBUG pos=%d src[pos]='%c'\n", pos, src[pos]);
	while (src[pos] == ' ' || src[pos] == '\t') pos++;
	int i = 0;
	char cond[1024];
	int depth = 1;
	while (src[pos] != '\0' && depth > 0) {
		if (src[pos] == '(') depth++;
		else if (src[pos] == ')') { depth--; if (depth == 0) break; }
		if (i < 1023) cond[i++] = src[pos];
		pos++;
	}
	cond[i] = '\0';
	if (src[pos] == ')') pos++;
	fprintf(stderr, "DEBUG cond='%s' pos=%d src[pos]='%c'\n", cond, pos, src[pos]);
	advance();
	fprintf(out, "\t%s (%s) {\n", keyword, cond);
	parseblock();
	fprintf(out, "\t}\n");
}

//unreadable garbage

void parseif()     { parsecondblock("if"); }
void parsewhile()  { parsecondblock("while"); }
void parseelseif() { parsecondblock("else if"); }

void parseelse() {
	expect(T_RPARAN); // (
	expect(T_LPARAN); // )
	fprintf(out, "\telse {\n");
	parseblock();
	fprintf(out, "\t}\n");
}

// Still dont know what this dose.

void parsecall() {
	char name[256];
	strncpy(name, current.value, 255);
	name[255] = '\0';
	advance();

	if (strcmp(name, "if") == 0) { parseif(); return; }
	if (strcmp(name, "while") == 0) { parsewhile(); return; }
	if (strcmp(name, "else") == 0) { parseelse(); return; }

	if (strcmp(name, "raw") == 0) {
		expect(T_RPARAN);
		int i = 0;
		char arg[1024];
		while (src[pos] == ' ' || src[pos] == '\t') pos++;
		int depth = 1;
		while (src[pos] != '\0' && depth > 0) {
			if (src[pos] == '(') depth++;
			else if (src[pos] == ')') { depth--; if (depth == 0) break; }
			if (i < 1023) arg[i++] = src[pos];
			pos++;
		}
		arg[i] = '\0';
		if (src[pos] == ')') pos++;
		advance();
		expect(T_SEMI);
		fprintf(out, "%s\n", arg);
		printf("WARNING: raw() IS RAW OUTPUT, PRONE TO ERRORS!\n");
		return;
	}

	expect(T_RPARAN);
		char args[1024] = "";
		int first = 1;
		while (!check(T_LPARAN) && !check(T_EOF)) {
			if (!first) strncat(args, ", ", 1023 - strlen(args));
			first = 0;
			if (check(T_STRING)) {
				strncat(args, "\"", 1023 - strlen(args));
				strncat(args, current.value, 1023 - strlen(args));
				strncat(args, "\"", 1023 - strlen(args));
			} else {
				strncat(args, current.value, 1023 - strlen(args));
			}
			advance();
			if (check(T_COMMA)) advance();
		}
	expect(T_LPARAN);
	expect(T_SEMI);

	if (strcmp(name, "ret") == 0) {
		fprintf(out, "\treturn %s;\n", args);
		return;
	}
	fprintf(out, "\t%s(%s);\n", name, args);
}

// Kinda know what this dose.

void parseassign() {
	char name[256];
	strncpy(name, current.value, 255);
	name[255] = '\0';
	advance();
	char expr[1024] = "";
	while (!check(T_SEMI) && !check(T_EOF)) {
		strncat(expr, current.value, 1023 - strlen(expr));
		advance();
	}
	expect(T_SEMI);
	fprintf(out, "\t%s = %s;\n", name, expr);
}

// I know what this dose

void parsestatement() {
	if (check(T_DEF))
		parsevar();
	else if (check(T_IDENT)) {
		int savedp = pos;
		Token savedt = current;

		advance();
		if (check(T_RPARAN)) {
			current = savedt;
			pos = savedp;
			parsecall();
		} else if (check(T_ASSIGN)) {
			current = savedt;
			parseassign();
		}
	} else {
		fprintf(stderr, "Unexpected token: %s\n", current.value);
		exit(1);
	}
}

// This is actually readable

int parsefunc() {
	advance();
	char name[256];
	strncpy(name, current.value, 255);
	name[255] = '\0';
	advance();
	expect(T_RPARAN);
		char params[1024] = "";
		int first = 1;
		while (!check(T_LPARAN) && !check(T_EOF)) {
			if (!first) strncat(params, ", ", 1023 - strlen(params));
			first = 0;
			strncat(params, "int ", 1023 - strlen(params));
			strncat(params, current.value, 1023 - strlen(params));
			advance();
			if (check(T_COMMA)) advance();
		}
		expect(T_LPARAN);
		expect(T_RBRACE);
		fprintf(out, "int %s(%s) {\n", name, params);
		while (!check(T_LBRACE) && !check(T_EOF)) {
			parsestatement();
		}
		expect(T_LBRACE);
		fprintf(out, "\treturn 0;\n}\n");
		return 0;
}

// Straight up useless, parsestatement() is like the cooler parse function

void parse() {
	pos = 0; advance();
	while (!check(T_EOF)) {
		if (check(T_F)) {
			parsefunc();
		} else if (check(T_DEF)) {
			parsevar();
		} else if (check(T_IDENT)) {
			parsecall();
		} else {
			fprintf(stderr, "Unexpected token: %s\n", current.value);
			exit(1);
		}
	}
}

// I dont even touch this anymore

int main(int argc, char** argv) {
	if (argc < 2) {
		fprintf(stderr, "Usage: %s <input> <output>\n", argv[0]);
		return 1;
	}
	FILE *f = fopen(argv[1], "r");
	if (!f) {
		fprintf(stderr, "Error: could not open input file '%s'\n", argv[1]);
		return 1;
	}
	fseek(f, 0, SEEK_END);
	long len = ftell(f);
	rewind(f);
	src = malloc(len + 1);
	if (!src) {
		fprintf(stderr, "Error: out of memory\n");
		fclose(f);
		return 1;
	}
	fread(src, 1, len, f);
	src[len] = '\0';
	fclose(f);

	out = fopen("out.c", "w");
	if (!out) {
		fprintf(stderr, "Error: could not open output file '%s'\n", argv[2]);
		free(src);
		return 1;
	}
	fprintf(out, "#include <stdio.h>\n");
	parse();
	fclose(out);
	free(src);
	printf("Compilation completed with 0 error(s). At least, i think.\n");
	char cmd[512];
	snprintf(cmd, sizeof(cmd), "gcc ./out.c -o %s", argv[2]);
	system(cmd);
	system("rm ./out.c");
	return 0;
}
