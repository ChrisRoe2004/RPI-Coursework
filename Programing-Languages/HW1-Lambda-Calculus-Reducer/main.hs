import PA1Helper  -- Import helper functions and types defined in PA1Helper
import System.Environment (getArgs)  -- To handle command-line arguments
import Data.List (nub)  -- For removing duplicates from lists

-- Helper function to retrieve all free variables in a lambda expression
-- Free variables are those that are used in the expression but not bound by any lambda abstraction
freeVars :: Lexp -> [String]
freeVars (Atom v) = [v]  -- If the expression is an atomic variable, it's a free variable
freeVars (Lambda v body) = filter (/= v) (freeVars body)  -- In a Lambda expression, exclude the bound variable from the list of free variables
freeVars (Apply e1 e2) = nub (freeVars e1 ++ freeVars e2)  -- In an application, combine free variables from both sub-expressions, removing duplicates

-- Helper function to retrieve all bound variables in a lambda expression
-- Bound variables are those introduced by a lambda abstraction and do not exist outside it
boundVars :: Lexp -> [String]
boundVars (Atom _) = []  -- Atomic variables are not bound
boundVars (Lambda v body) = v : boundVars body  -- In a Lambda expression, include the bound variable and recurse into the body
boundVars (Apply e1 e2) = boundVars e1 ++ boundVars e2  -- In an application, collect bound variables from both sub-expressions

-- Generate the next available letter for alpha renaming based on the given variable
-- This helps to avoid variable name conflicts when performing substitutions
nextAvailableVar :: String -> [String] -> String
nextAvailableVar var used = 
  let currentChar = head var
      alphabet = ['a'..'z']
      letters = case break (== currentChar) alphabet of
          (before, _:after) -> after ++ before ++ [currentChar]
          _ -> alphabet
      candidates = map (:[]) letters ++ [var ++ show n | n <- [(1 :: Integer)..]]
  in head (filter (`notElem` used) candidates)

-- Alpha renaming: renames bound variables to avoid conflicts with free variables
-- Used to resolve naming conflicts when performing substitutions
alphaRename :: String -> String -> Lexp -> Lexp
alphaRename old new (Atom v)
  | v == old  = Atom new  -- If the variable matches the old name, rename it
  | otherwise = Atom v  -- Otherwise, return the original variable
alphaRename old new lexp@(Lambda v body)
  | v == old  = lexp
  | otherwise = Lambda v (alphaRename old new body)
alphaRename old new (Apply e1 e2) = Apply (alphaRename old new e1) (alphaRename old new e2)  -- Recursively rename in both sub-expressions

-- Substitute variable `var` in `body` with `replacement`
-- Replaces all occurrences of a variable in an expression with another expression
substitute :: String -> Lexp -> Lexp -> Lexp
substitute var replacement (Atom v)
  | v == var  = replacement  -- If the atomic variable matches, replace it with the replacement expression
  | otherwise = Atom v  -- Otherwise, return the original atomic variable
substitute var replacement lexp@(Lambda v body)
  | v == var  = lexp  -- Don't substitute in shadowed variables (bound variables)
  | var `notElem` freeVars body = lexp
  | v `elem` freeVars replacement =  -- If there's a conflict with free variables in the replacement expression, do alpha renaming
      let fresh = nextAvailableVar v (var : v : freeVars body ++ freeVars replacement ++ boundVars body)
      in Lambda fresh (substitute var replacement (alphaRename v fresh body))  -- Rename to avoid conflict and perform substitution
  | otherwise = Lambda v (substitute var replacement body)  -- Otherwise, just substitute in the body
substitute var replacement (Apply e1 e2) =
    Apply (substitute var replacement e1) (substitute var replacement e2)  -- Substitute in both sub-expressions

-- Beta reduction: applies a function to its argument by replacing the bound variable with the argument
-- This is the core of lambda calculus function application
betaReduce :: Lexp -> Maybe Lexp
betaReduce (Apply (Lambda var body) arg) = Just (substitute var arg body)
betaReduce (Apply e1 e2) =
    case betaReduce e1 of
        Just reduced -> Just (Apply reduced e2)
        Nothing -> Apply e1 <$> betaReduce e2
betaReduce (Lambda var body) = Lambda var <$> betaReduce body
betaReduce _ = Nothing

-- Eta conversion: simplifies expressions of the form \x.(f x) to f
-- This reduces redundant lambda abstractions
etaConvert :: Lexp -> Lexp
etaConvert (Lambda v (Apply f (Atom x)))
  | v == x && v `notElem` freeVars f = f  -- Perform eta reduction if the variable is the same and not free in f
etaConvert (Lambda v body) = Lambda v (etaConvert body)  -- Recursively reduce the body of the Lambda
etaConvert (Apply e1 e2) = Apply (etaConvert e1) (etaConvert e2)  -- Recursively reduce both sub-expressions
etaConvert lexp = lexp  -- Return the expression if it cannot be reduced further

-- Normalize an expression using leftmost-outermost beta reduction, then eta conversion.
normalize :: Lexp -> Lexp
normalize lexp =
    case betaReduce lexp of
        Just reduced -> normalize reduced
        Nothing ->
            let etaReduced = etaConvert lexp
            in if etaReduced == lexp then lexp else normalize etaReduced

-- Entry point of the program
main = do
    args <- getArgs  -- Retrieve command-line arguments
    let inFile = case args of { x:_ -> x; _ -> "input.lambda.txt" }  -- Determine the input file or use default
    let outFile = case args of { x:y:_ -> y; _ -> "output.lambda.txt" }  -- Determine the output file or use default
    runProgram inFile outFile normalize  -- Execute the program with the specified input/output files and normalization function
