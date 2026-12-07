**Parser & Recursive Descent Pipeline**

The parser receives the tokens from the lexer and forms an Abstract Syntax Tree (AST) for each statement, which is a binary tree representing the expression (mathematical or boolean) within the statement.
The AST organizes the expression by keeping operator nodes as the parent of number and variable nodes, so that each operator binds together its two subtrees (sub-expressions). This is called **recursive descent**.

**Math Expression Parser**

For math expressions (eg. _let x = 5 * 3 + 2;_), the parser breaks down the expression into terms and factors. A **factor** is the most basic unit, either a variable node or a number node,
or an expression inside parentheses. I treated a parenthesized expression as a factor since it has the highest precedence and represents a single value. A term is a group of factors combined
by multiplication or division, which is the next highest precedence after the factor. For example, I would make _5 * 3_ a term.

