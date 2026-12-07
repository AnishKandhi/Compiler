**Lexer Pipeline**

The lexer breaks the entire code into individual tokens, such as variable identifiers, logical operators, math operators, brackets, semicolons, and keywords (let, if).

I chose to store these tokens as enumerated types.

<img width="214" height="724" alt="image" src="https://github.com/user-attachments/assets/b5bfb9a3-8d44-473d-b658-ec7372275fcb" />

I represented each token as a structure with a type (the token's enumerated identity) and a value (the string/number the token equals).

Here is a breakdown of how I tokenized sample user code.

<img width="1312" height="1199" alt="image" src="https://github.com/user-attachments/assets/4bc48e6a-f620-42ec-923e-2fe6bb2ac97c" />


To extract each token, I iterated through each character in the code and checked for signs of each token before extracting the full object. For example, in my tokenizer below, I checked for if the current character was in the alphabet; if it was, it could have been the start of an if statement, let statement, else statement, while loop, or print statement. Therefore, I kept iterating 
past it until the string of alpahetic characters ended, and checked which token it represented. All tokens were added to a **tokens** vector, to be parsed later.

<img width="499" height="856" alt="image" src="https://github.com/user-attachments/assets/3d53cc2d-bfdd-4d80-8eb0-1f21a577d3f2" />


I also checked for numerical tokens and packed numbers into Token objects with values represented as strings. I also searched in groups of 1-2 characters to check for logical and conditional boolean operators.

<img width="755" height="503" alt="image" src="https://github.com/user-attachments/assets/67fbeda2-e09e-4639-a949-4baac1e486a5" />

If none of the tokens above were caught, I lastly checked if the current token was an operator, bracket, or parenthesis, as all of these are single-character tokens. 

<img width="486" height="816" alt="image" src="https://github.com/user-attachments/assets/3523f442-56de-4242-b843-186844871c48" />
