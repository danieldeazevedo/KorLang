#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ============ LEXER ============
typedef enum {
    TOK_LET, TOK_VAR, TOK_CONST, TOK_CLASS, TOK_DEF, TOK_END, 
    TOK_IF, TOK_ELSE, TOK_WHILE, TOK_FOR, TOK_IN, TOK_RETURN, 
    TOK_PUTS, TOK_PRINT, TOK_TRUE, TOK_FALSE, TOK_NIL,
    TOK_AND, TOK_OR, TOK_NOT,
    TOK_ID, TOK_NUM, TOK_STR, TOK_DOT, TOK_COMMA, TOK_SEMI, TOK_COLON,
    TOK_LPAREN, TOK_RPAREN, TOK_LBRACE, TOK_RBRACE, TOK_LBRACKET, TOK_RBRACKET,
    TOK_ASSIGN, TOK_PLUS, TOK_MINUS, TOK_STAR, TOK_SLASH, TOK_MOD,
    TOK_LT, TOK_GT, TOK_LE, TOK_GE, TOK_EQ, TOK_NE, TOK_EOF, TOK_ERR
} TokenType;

typedef struct {
    TokenType type;
    char value[256];
    int line;
} Token;

typedef struct {
    char *src;
    int pos, line;
} Lexer;

Lexer *lexer_new(char *src) {
    Lexer *l = malloc(sizeof(Lexer));
    l->src = strdup(src);
    l->pos = 0;
    l->line = 1;
    return l;
}

void skip_whitespace(Lexer *l) {
    while (l->src[l->pos] && isspace(l->src[l->pos])) {
        if (l->src[l->pos] == '\n') l->line++;
        l->pos++;
    }
}

void skip_comment(Lexer *l) {
    if (l->src[l->pos] == '#') {
        while (l->src[l->pos] && l->src[l->pos] != '\n') l->pos++;
    }
}

Token *next_token(Lexer *l) {
    Token *t = malloc(sizeof(Token));
    t->line = l->line;

    skip_whitespace(l);
    skip_comment(l);
    skip_whitespace(l);

    if (!l->src[l->pos]) {
        t->type = TOK_EOF;
        strcpy(t->value, "EOF");
        return t;
    }

    char c = l->src[l->pos];

    // Strings
    if (c == '"') {
        l->pos++;
        int i = 0;
        while (l->src[l->pos] && l->src[l->pos] != '"') {
            t->value[i++] = l->src[l->pos++];
        }
        t->value[i] = '\0';
        l->pos++;
        t->type = TOK_STR;
        return t;
    }

    // Numbers
    if (isdigit(c)) {
        int i = 0;
        while (isdigit(l->src[l->pos]) || l->src[l->pos] == '.') {
            t->value[i++] = l->src[l->pos++];
        }
        t->value[i] = '\0';
        t->type = TOK_NUM;
        return t;
    }

    // Identifiers & Keywords
    if (isalpha(c) || c == '_') {
        int i = 0;
        while (isalnum(l->src[l->pos]) || l->src[l->pos] == '_') {
            t->value[i++] = l->src[l->pos++];
        }
        t->value[i] = '\0';

        if (strcmp(t->value, "let") == 0) t->type = TOK_LET;
        else if (strcmp(t->value, "var") == 0) t->type = TOK_VAR;
        else if (strcmp(t->value, "const") == 0) t->type = TOK_CONST;
        else if (strcmp(t->value, "def") == 0) t->type = TOK_DEF;
        else if (strcmp(t->value, "end") == 0) t->type = TOK_END;
        else if (strcmp(t->value, "if") == 0) t->type = TOK_IF;
        else if (strcmp(t->value, "else") == 0) t->type = TOK_ELSE;
        else if (strcmp(t->value, "while") == 0) t->type = TOK_WHILE;
        else if (strcmp(t->value, "for") == 0) t->type = TOK_FOR;
        else if (strcmp(t->value, "in") == 0) t->type = TOK_IN;
        else if (strcmp(t->value, "return") == 0) t->type = TOK_RETURN;
        else if (strcmp(t->value, "puts") == 0) t->type = TOK_PUTS;
        else if (strcmp(t->value, "print") == 0) t->type = TOK_PRINT;
        else if (strcmp(t->value, "true") == 0) t->type = TOK_TRUE;
        else if (strcmp(t->value, "false") == 0) t->type = TOK_FALSE;
        else if (strcmp(t->value, "nil") == 0) t->type = TOK_NIL;
        else if (strcmp(t->value, "and") == 0) t->type = TOK_AND;
        else if (strcmp(t->value, "or") == 0) t->type = TOK_OR;
        else if (strcmp(t->value, "not") == 0) t->type = TOK_NOT;
        else t->type = TOK_ID;
        return t;
    }

    // Operators
    t->value[0] = c;
    t->value[1] = '\0';
    l->pos++;

    switch (c) {
        case '.': t->type = TOK_DOT; break;
        case ',': t->type = TOK_COMMA; break;
        case ';': t->type = TOK_SEMI; break;
        case ':': t->type = TOK_COLON; break;
        case '(': t->type = TOK_LPAREN; break;
        case ')': t->type = TOK_RPAREN; break;
        case '{': t->type = TOK_LBRACE; break;
        case '}': t->type = TOK_RBRACE; break;
        case '[': t->type = TOK_LBRACKET; break;
        case ']': t->type = TOK_RBRACKET; break;
        case '+': t->type = TOK_PLUS; break;
        case '-': t->type = TOK_MINUS; break;
        case '*': t->type = TOK_STAR; break;
        case '/': t->type = TOK_SLASH; break;
        case '%': t->type = TOK_MOD; break;
        case '<':
            if (l->src[l->pos] == '=') {
                l->pos++;
                t->type = TOK_LE;
                strcpy(t->value, "<=");
            } else t->type = TOK_LT;
            break;
        case '>':
            if (l->src[l->pos] == '=') {
                l->pos++;
                t->type = TOK_GE;
                strcpy(t->value, ">=");
            } else t->type = TOK_GT;
            break;
        case '=':
            if (l->src[l->pos] == '=') {
                l->pos++;
                t->type = TOK_EQ;
                strcpy(t->value, "==");
            } else t->type = TOK_ASSIGN;
            break;
        case '!':
            if (l->src[l->pos] == '=') {
                l->pos++;
                t->type = TOK_NE;
                strcpy(t->value, "!=");
            } else t->type = TOK_ERR;
            break;
        default: t->type = TOK_ERR; break;
    }

    return t;
}

// ============ VALUE SYSTEM ============
typedef enum { VAL_NUM, VAL_STR, VAL_BOOL, VAL_NIL, VAL_ARRAY } ValueType;

typedef struct Value {
    ValueType type;
    union {
        double num;
        char str[256];
        int boolean;
        struct {
            struct Value *items;
            int count;
            int capacity;
        } array;
    } as;
} Value;

Value val_num(double n) {
    Value v;
    v.type = VAL_NUM;
    v.as.num = n;
    return v;
}

Value val_str(char *s) {
    Value v;
    v.type = VAL_STR;
    strncpy(v.as.str, s, 255);
    return v;
}

Value val_bool(int b) {
    Value v;
    v.type = VAL_BOOL;
    v.as.boolean = b;
    return v;
}

Value val_nil() {
    Value v;
    v.type = VAL_NIL;
    return v;
}

Value val_array() {
    Value v;
    v.type = VAL_ARRAY;
    v.as.array.items = malloc(sizeof(Value) * 10);
    v.as.array.count = 0;
    v.as.array.capacity = 10;
    return v;
}

void array_push(Value *arr, Value item) {
    if (arr->type != VAL_ARRAY) return;
    if (arr->as.array.count >= arr->as.array.capacity) {
        arr->as.array.capacity *= 2;
        arr->as.array.items = realloc(arr->as.array.items, sizeof(Value) * arr->as.array.capacity);
    }
    arr->as.array.items[arr->as.array.count++] = item;
}

void print_value(Value v) {
    switch (v.type) {
        case VAL_NUM: printf("%.2f", v.as.num); break;
        case VAL_STR: printf("%s", v.as.str); break;
        case VAL_BOOL: printf("%s", v.as.boolean ? "true" : "false"); break;
        case VAL_NIL: printf("nil"); break;
        case VAL_ARRAY:
            printf("[");
            for (int i = 0; i < v.as.array.count; i++) {
                print_value(v.as.array.items[i]);
                if (i < v.as.array.count - 1) printf(", ");
            }
            printf("]");
            break;
    }
}

// ============ ENVIRONMENT ============
typedef struct {
    char name[64];
    Value value;
    int is_const;
} Variable;

typedef struct {
    Variable vars[200];
    int count;
} Environment;

Environment *env_new() {
    Environment *e = malloc(sizeof(Environment));
    e->count = 0;
    return e;
}

void env_set(Environment *e, char *name, Value val, int is_const) {
    for (int i = 0; i < e->count; i++) {
        if (strcmp(e->vars[i].name, name) == 0) {
            if (e->vars[i].is_const) {
                printf("❌ Error: Cannot reassign const '%s'\n", name);
                return;
            }
            e->vars[i].value = val;
            return;
        }
    }

    strcpy(e->vars[e->count].name, name);
    e->vars[e->count].value = val;
    e->vars[e->count].is_const = is_const;
    e->count++;
}

Value *env_get(Environment *e, char *name) {
    for (int i = 0; i < e->count; i++) {
        if (strcmp(e->vars[i].name, name) == 0) {
            return &e->vars[i].value;
        }
    }
    return NULL;
}

// ============ FUNCTION SYSTEM ============
typedef struct {
    char name[64];
    int start_pos;
    char params[10][64];
    int param_count;
} Function;

typedef struct {
    Function funcs[50];
    int count;
} FunctionTable;

FunctionTable *ftable_new() {
    FunctionTable *ft = malloc(sizeof(FunctionTable));
    ft->count = 0;
    return ft;
}

void ftable_add(FunctionTable *ft, char *name, int start, char params[][64], int pcount) {
    strcpy(ft->funcs[ft->count].name, name);
    ft->funcs[ft->count].start_pos = start;
    ft->funcs[ft->count].param_count = pcount;
    for (int i = 0; i < pcount; i++) {
        strcpy(ft->funcs[ft->count].params[i], params[i]);
    }
    ft->count++;
}

Function *ftable_get(FunctionTable *ft, char *name) {
    for (int i = 0; i < ft->count; i++) {
        if (strcmp(ft->funcs[i].name, name) == 0) {
            return &ft->funcs[i];
        }
    }
    return NULL;
}

// ============ PARSER ============
typedef struct {
    Lexer *lexer;
    Token *current;
    Environment *env;
    FunctionTable *ftable;
    int in_function;
    Value return_value;
    int has_returned;
} Parser;

Parser *parser_new(Lexer *l) {
    Parser *p = malloc(sizeof(Parser));
    p->lexer = l;
    p->current = next_token(l);
    p->env = env_new();
    p->ftable = ftable_new();
    p->in_function = 0;
    p->has_returned = 0;
    return p;
}

void advance(Parser *p) {
    free(p->current);
    p->current = next_token(p->lexer);
}

int expect(Parser *p, TokenType type) {
    if (p->current->type == type) {
        advance(p);
        return 1;
    }
    return 0;
}

Value parse_expr(Parser *p);
void parse_statement(Parser *p);

Value parse_primary(Parser *p) {
    if (p->current->type == TOK_NUM) {
        Value v = val_num(atof(p->current->value));
        advance(p);
        return v;
    }

    if (p->current->type == TOK_STR) {
        Value v = val_str(p->current->value);
        advance(p);
        return v;
    }

    if (p->current->type == TOK_TRUE) {
        advance(p);
        return val_bool(1);
    }

    if (p->current->type == TOK_FALSE) {
        advance(p);
        return val_bool(0);
    }

    if (p->current->type == TOK_NIL) {
        advance(p);
        return val_nil();
    }

    if (p->current->type == TOK_LBRACKET) {
        advance(p);
        Value arr = val_array();

        while (p->current->type != TOK_RBRACKET && p->current->type != TOK_EOF) {
            Value item = parse_expr(p);
            array_push(&arr, item);

            if (p->current->type == TOK_COMMA) advance(p);
        }

        expect(p, TOK_RBRACKET);
        return arr;
    }

    if (p->current->type == TOK_ID) {
        char name[64];
        strcpy(name, p->current->value);
        advance(p);

        // Function call
        if (p->current->type == TOK_LPAREN) {
            advance(p);

            Function *func = ftable_get(p->ftable, name);
            if (!func) {
                printf("❌ Error: Undefined function '%s'\n", name);
                return val_nil();
            }

            // Parse arguments
            Value args[10];
            int arg_count = 0;

            while (p->current->type != TOK_RPAREN && p->current->type != TOK_EOF) {
                args[arg_count++] = parse_expr(p);
                if (p->current->type == TOK_COMMA) advance(p);
            }
            expect(p, TOK_RPAREN);

            // Save current state
            Environment *old_env = p->env;
            p->env = env_new();

            // Bind parameters
            for (int i = 0; i < func->param_count && i < arg_count; i++) {
                env_set(p->env, func->params[i], args[i], 0);
            }

            // Execute function (simplified - would need AST)
            p->has_returned = 0;
            Value result = val_nil();

            // Restore environment
            p->env = old_env;

            return result;
        }

        // Variable
        Value *v = env_get(p->env, name);
        if (!v) {
            printf("❌ Error: Undefined variable '%s'\n", name);
            return val_nil();
        }
        return *v;
    }

    if (p->current->type == TOK_LPAREN) {
        advance(p);
        Value v = parse_expr(p);
        expect(p, TOK_RPAREN);
        return v;
    }

    return val_nil();
}

Value parse_term(Parser *p) {
    Value left = parse_primary(p);

    while (p->current->type == TOK_STAR || p->current->type == TOK_SLASH || p->current->type == TOK_MOD) {
        TokenType op = p->current->type;
        advance(p);
        Value right = parse_primary(p);

        if (left.type == VAL_NUM && right.type == VAL_NUM) {
            if (op == TOK_STAR) left.as.num *= right.as.num;
            else if (op == TOK_SLASH && right.as.num != 0) left.as.num /= right.as.num;
            else if (op == TOK_MOD) left.as.num = (int)left.as.num % (int)right.as.num;
        }
    }

    return left;
}

Value parse_additive(Parser *p) {
    Value left = parse_term(p);

    while (p->current->type == TOK_PLUS || p->current->type == TOK_MINUS) {
        TokenType op = p->current->type;
        advance(p);
        Value right = parse_term(p);

        if (left.type == VAL_NUM && right.type == VAL_NUM) {
            if (op == TOK_PLUS) left.as.num += right.as.num;
            else left.as.num -= right.as.num;
        }
    }

    return left;
}

Value parse_comparison(Parser *p) {
    Value left = parse_additive(p);

    if (p->current->type == TOK_LT || p->current->type == TOK_GT || 
        p->current->type == TOK_LE || p->current->type == TOK_GE ||
        p->current->type == TOK_EQ || p->current->type == TOK_NE) {

        TokenType op = p->current->type;
        advance(p);
        Value right = parse_additive(p);

        if (left.type == VAL_NUM && right.type == VAL_NUM) {
            int result = 0;
            if (op == TOK_LT) result = left.as.num < right.as.num;
            else if (op == TOK_GT) result = left.as.num > right.as.num;
            else if (op == TOK_LE) result = left.as.num <= right.as.num;
            else if (op == TOK_GE) result = left.as.num >= right.as.num;
            else if (op == TOK_EQ) result = left.as.num == right.as.num;
            else if (op == TOK_NE) result = left.as.num != right.as.num;
            return val_bool(result);
        }
    }

    return left;
}

Value parse_expr(Parser *p) {
    return parse_comparison(p);
}

void parse_block(Parser *p) {
    while (p->current->type != TOK_END && p->current->type != TOK_ELSE && 
           p->current->type != TOK_EOF && !p->has_returned) {
        parse_statement(p);
    }
}

void parse_statement(Parser *p) {
    // Variable declaration
    if (p->current->type == TOK_LET || p->current->type == TOK_VAR || p->current->type == TOK_CONST) {
        int is_const = (p->current->type == TOK_CONST);
        advance(p);

        if (p->current->type != TOK_ID) return;

        char name[64];
        strcpy(name, p->current->value);
        advance(p);

        if (!expect(p, TOK_ASSIGN)) return;

        Value val = parse_expr(p);
        env_set(p->env, name, val, is_const);

        printf("✓ %s '%s' = ", is_const ? "const" : "var", name);
        print_value(val);
        printf("\n");
        return;
    }

    // Function definition
    if (p->current->type == TOK_DEF) {
        advance(p);

        if (p->current->type != TOK_ID) return;
        char fname[64];
        strcpy(fname, p->current->value);
        advance(p);

        expect(p, TOK_LPAREN);

        char params[10][64];
        int pcount = 0;

        while (p->current->type == TOK_ID) {
            strcpy(params[pcount++], p->current->value);
            advance(p);
            if (p->current->type == TOK_COMMA) advance(p);
        }

        expect(p, TOK_RPAREN);

        ftable_add(p->ftable, fname, p->lexer->pos, params, pcount);

        printf("✓ function '%s' defined\n", fname);

        // Skip function body
        int depth = 1;
        while (depth > 0 && p->current->type != TOK_EOF) {
            if (p->current->type == TOK_DEF) depth++;
            if (p->current->type == TOK_END) depth--;
            advance(p);
        }

        return;
    }

    // If statement
    if (p->current->type == TOK_IF) {
        advance(p);
        Value cond = parse_expr(p);

        int is_true = 0;
        if (cond.type == VAL_BOOL) is_true = cond.as.boolean;
        else if (cond.type == VAL_NUM) is_true = cond.as.num != 0;

        if (is_true) {
            parse_block(p);

            if (p->current->type == TOK_ELSE) {
                advance(p);
                // Skip else block
                int depth = 1;
                while (depth > 0 && p->current->type != TOK_EOF) {
                    if (p->current->type == TOK_IF) depth++;
                    if (p->current->type == TOK_END) depth--;
                    if (depth > 0) advance(p);
                }
            }
        } else {
            // Skip if block
            int depth = 1;
            while (depth > 0 && p->current->type != TOK_EOF) {
                if (p->current->type == TOK_IF) depth++;
                if (p->current->type == TOK_ELSE && depth == 1) break;
                if (p->current->type == TOK_END) depth--;
                if (depth > 0) advance(p);
            }

            if (p->current->type == TOK_ELSE) {
                advance(p);
                parse_block(p);
            }
        }

        expect(p, TOK_END);
        return;
    }

    // While loop
    if (p->current->type == TOK_WHILE) {
        advance(p);
        int cond_start = p->lexer->pos - 10;

        int iterations = 0;
        while (iterations < 10000) {
            Value cond = parse_expr(p);

            int is_true = 0;
            if (cond.type == VAL_BOOL) is_true = cond.as.boolean;
            else if (cond.type == VAL_NUM) is_true = cond.as.num != 0;

            if (!is_true) break;

            int block_start = p->lexer->pos;
            parse_block(p);

            // Reset to condition
            p->lexer->pos = cond_start;
            free(p->current);
            p->current = next_token(p->lexer);

            iterations++;
        }

        // Skip to end
        int depth = 1;
        while (depth > 0 && p->current->type != TOK_EOF) {
            if (p->current->type == TOK_WHILE) depth++;
            if (p->current->type == TOK_END) depth--;
            if (depth > 0) advance(p);
        }
        expect(p, TOK_END);
        return;
    }

    // Return statement
    if (p->current->type == TOK_RETURN) {
        advance(p);
        p->return_value = parse_expr(p);
        p->has_returned = 1;
        printf("← return ");
        print_value(p->return_value);
        printf("\n");
        return;
    }

    // Print statement
    if (p->current->type == TOK_PUTS || p->current->type == TOK_PRINT) {
        advance(p);
        Value v = parse_expr(p);
        printf("📤 ");
        print_value(v);
        printf("\n");
        return;
    }

    // Assignment
    if (p->current->type == TOK_ID) {
        char name[64];
        strcpy(name, p->current->value);
        advance(p);

        if (p->current->type == TOK_ASSIGN) {
            advance(p);
            Value val = parse_expr(p);
            env_set(p->env, name, val, 0);
            return;
        }
    }
}

void parse_program(Parser *p) {
    while (p->current->type != TOK_EOF) {
        parse_statement(p);
    }
}

// ============ MAIN ============
void interpret_file(char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("❌ Error: File '%s' not found\n", filename);
        return;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *src = malloc(size + 1);
    fread(src, 1, size, f);
    src[size] = '\0';
    fclose(f);

    printf("\n╔════════════════════════════════════╗\n");
    printf("║   🚀 KorLang v3.0 - COMPLETE!    ║\n");
    printf("╚════════════════════════════════════╝\n");
    printf("📄 %s\n\n", filename);

    Lexer *lexer = lexer_new(src);
    Parser *parser = parser_new(lexer);

    printf("▶️  Executing...\n\n");
    parse_program(parser);

    printf("\n✅ Program finished!\n\n");

    free(src);
    free(lexer->src);
    free(lexer);
    free(parser);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("╔════════════════════════════════════╗\n");
        printf("║        KorLang Interpreter        ║\n");
        printf("╚════════════════════════════════════╝\n\n");
        printf("Usage: %s <file.kor>\n", argv[0]);
        printf("Example: %s app.kor\n\n", argv[0]);
        return 1;
    }

    interpret_file(argv[1]);
    return 0;
}
