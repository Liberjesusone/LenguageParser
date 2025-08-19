/**
   @author:
   @id:
*/

#include <PR3PL.hpp>

Unit::Unit() noexcept
{
    // empty
}

std::shared_ptr<Expression> Unit::eval(Environment&) const
{
    return std::make_shared<Unit>();
}

std::string Unit::to_string() const noexcept
{
    return "()";
}

Int::Int(int _value) noexcept
    : value{_value}
{
    // empty
}

std::shared_ptr<Expression> Int::eval(Environment&) const
{
    return std::make_shared<Int>(this->value);
}

std::string Int::to_string() const noexcept
{
    return "(" + std::to_string(value) + ")";
}

int Int::get_value() const noexcept
{
    return value;
}

Id::Id(const std::string& _value) noexcept
    : value{_value}
{
    // empty
}

std::shared_ptr<Expression> Id::eval(Environment&) const
{
    std::shared_ptr<Id> myExpression = std::make_shared<Id>(this->value);
    return myExpression;
}

std::string Id::to_string() const noexcept
{
    return "(" + value + ")";
}

const std::string& Id::get_value() const noexcept
{
    return value;
}

std::shared_ptr<Expression> IsUnit::eval(Environment& env) const
{
    auto expression = this->get_expression();
    
    if (typeid( *(expression->eval(env))  ) == typeid(  *(std::make_shared<Unit>())  )  )
       return std::make_shared<Int>(1); 
    else 
       return std::make_shared<Int>(0);
}

std::string IsUnit::to_string() const noexcept
{
    return "(isunit" + UnaryExpression::get_expression()->to_string() + ")";
}

std::shared_ptr<Expression> Pair::eval(Environment& env) const
{
    auto result1 = this->get_left_expression()->eval(env);
    auto result2 = this->get_right_expression()->eval(env);

    std::shared_ptr<Pair> result = std::make_shared<Pair>(result1, result2);

    return result;
}

std::string Pair::to_string() const noexcept
{
    return "(pair"
        + BinaryExpression::get_left_expression()->to_string()
        + BinaryExpression::get_right_expression()->to_string() + ")";
}

std::shared_ptr<Expression> Fst::eval(Environment& env) const
{
    auto expression = this->get_expression()->eval(env);

    auto pairResult = std::dynamic_pointer_cast<Pair>(expression);
    if (pairResult != nullptr)
        return pairResult->get_left_expression();
    else 
        throw TypeError("fst applied to non-pair");
}

std::string Fst::to_string() const noexcept
{
    return "(fst" + UnaryExpression::get_expression()->to_string() + ")";
}

std::shared_ptr<Expression> Snd::eval(Environment& env) const
{
    auto expression = this->get_expression()->eval(env);

    auto pairResult = std::dynamic_pointer_cast<Pair>(expression);
    if (pairResult != nullptr)
        return pairResult->get_right_expression();
    else 
        throw TypeError("snd applied to non-pair");
}

std::string Snd::to_string() const noexcept
{
    return "(snd" + UnaryExpression::get_expression()->to_string() + ")";
}

std::shared_ptr<Expression> Neg::eval(Environment& env) const
{
    auto expression = this->get_expression()->eval(env);   //evalua la expresion hija con el entorno actual

    std::shared_ptr<Int> intResult = std::dynamic_pointer_cast<Int>(expression);  //castea la expresion a un puntero a Int
    if (intResult != nullptr)  //si el casteo fue exitoso
        return std::make_shared<Int>(-intResult->get_value());  //devuelve un puntero a Int con el valor negativo de la expresion
    else 
        throw TypeError("negation applied to non-int");         //sino, lanza una excepcion
}

std::string Neg::to_string() const noexcept
{
    return "(-" + UnaryExpression::get_expression()->to_string() + ")";
}

std::shared_ptr<Expression> Add::eval(Environment& env) const
{
    auto leftExpression = this->get_left_expression()->eval(env);
    auto rightExpression = this->get_right_expression()->eval(env);

    std::shared_ptr<Int> leftInt = std::dynamic_pointer_cast<Int>(leftExpression);
    std::shared_ptr<Int> rightInt = std::dynamic_pointer_cast<Int>(rightExpression);

    if (leftInt != nullptr && rightInt != nullptr)
        return std::make_shared<Int>(leftInt->get_value() + rightInt->get_value());
    else 
        throw TypeError("addition applied to non-int");
}

std::string Add::to_string() const noexcept
{
    return "(+" +
        BinaryExpression::get_left_expression()->to_string() +
        BinaryExpression::get_right_expression()->to_string() + ")";
}

std::shared_ptr<Expression> Mul::eval(Environment& env) const
{
    auto leftExpression = this->get_left_expression()->eval(env);
    auto rightExpression = this->get_right_expression()->eval(env);

    std::shared_ptr<Int> leftInt = std::dynamic_pointer_cast<Int>(leftExpression);
    std::shared_ptr<Int> rightInt = std::dynamic_pointer_cast<Int>(rightExpression);

    if (leftInt != nullptr && rightInt != nullptr)
        return std::make_shared<Int>(leftInt->get_value() * rightInt->get_value());
    else 
        throw TypeError("multiplication applied to non-int");
}

std::string Mul::to_string() const noexcept
{
    return "(*" +
        BinaryExpression::get_left_expression()->to_string() +
        BinaryExpression::get_right_expression()->to_string() + ")";
}

std::shared_ptr<Expression> Div::eval(Environment& env) const
{
    auto leftExpression = this->get_left_expression()->eval(env);   
    auto rightExpression = this->get_right_expression()->eval(env);

    std::shared_ptr<Int> leftInt = std::dynamic_pointer_cast<Int>(leftExpression);
    std::shared_ptr<Int> rightInt = std::dynamic_pointer_cast<Int>(rightExpression);

    if (leftInt != nullptr && rightInt != nullptr)
    {
        if (rightInt->get_value() == 0)
            throw TypeError("division by zero");
        else
            return std::make_shared<Int>(leftInt->get_value() / rightInt->get_value());
    }
    else 
        throw TypeError("division applied to non-int");
}

std::string Div::to_string() const noexcept
{
    return "(/" +
        BinaryExpression::get_left_expression()->to_string() +
        BinaryExpression::get_right_expression()->to_string() + ")";
}

std::shared_ptr<Expression> Mod::eval(Environment& env) const
{
    auto leftExpression = this->get_left_expression()->eval(env);
    auto rightExpression = this->get_right_expression()->eval(env);

    std::shared_ptr<Int> leftInt = std::dynamic_pointer_cast<Int>(leftExpression);
    std::shared_ptr<Int> rightInt = std::dynamic_pointer_cast<Int>(rightExpression);

    if (leftInt != nullptr && rightInt != nullptr)
    {
        if (rightInt->get_value() == 0)
            throw TypeError("division by zero");
        else
            return std::make_shared<Int>(leftInt->get_value() % rightInt->get_value());
    }
    else 
        throw TypeError("module applied to non-int");
}

std::string Mod::to_string() const noexcept
{
    return "(%" +
        BinaryExpression::get_left_expression()->to_string() +
        BinaryExpression::get_right_expression()->to_string() + ")";
}

IfLesser::IfLesser(std::shared_ptr<Expression> _left_expression, std::shared_ptr<Expression> _right_expression, std::shared_ptr<Expression> _true_expression, std::shared_ptr<Expression> _false_expression) noexcept
    : BinaryExpression{_left_expression, _right_expression}, true_expression{_true_expression}, false_expression{_false_expression}
{
    // empty
}
    
std::shared_ptr<Expression> IfLesser::eval(Environment& env) const
{
    auto leftExpression = this->get_left_expression()->eval(env);
    auto rightExpression = this->get_right_expression()->eval(env);
    
    std::shared_ptr<Int> leftInt = std::dynamic_pointer_cast<Int>(leftExpression);
    std::shared_ptr<Int> rightInt = std::dynamic_pointer_cast<Int>(rightExpression);

    if (leftInt != nullptr && rightInt != nullptr)
    {
        if (leftInt->get_value() < rightInt->get_value())
            return true_expression->eval(env);
        else 
            return false_expression->eval(env);
    }
    else 
        throw TypeError("iflesser comparison applied to non-int");
}

std::string IfLesser::to_string() const noexcept
{
    return "(iflesser"
        + BinaryExpression::get_left_expression()->to_string()
        + BinaryExpression::get_right_expression()->to_string()
        + true_expression->to_string()
        + false_expression->to_string() + ")";
}

std::shared_ptr<Expression> Val::eval(Environment& env) const
{
    auto leftExpression = this->get_left_expression()->eval(env);

    std::shared_ptr<Id> id_expression = std::dynamic_pointer_cast<Id>(leftExpression);
    if (id_expression == nullptr) 
        throw TypeError("val applied to non-identifier");

    auto right_expression = this->get_right_expression()->eval(env);
    env.add(id_expression->get_value(), right_expression);

    return std::make_shared<Unit>();
}

std::string Val::to_string() const noexcept
{
    return "(val"
        + BinaryExpression::get_left_expression()->to_string()
        + BinaryExpression::get_right_expression()->to_string() + ")";
}

std::shared_ptr<Expression> Var::eval(Environment& env) const
{  
    auto expression = this->get_expression()->eval(env);

    std::shared_ptr<Id> id_expression = std::dynamic_pointer_cast<Id>(expression);

    if (id_expression == nullptr)
        throw TypeError("var applied to non-identifier");

    std::string id_name = id_expression->get_value();
    auto looked_expression = env.lookup(id_name);
    if (looked_expression == nullptr)
        throw NotFoundError("variable " + id_name + " does not exist");
    else 
        return looked_expression;
}

std::string Var::to_string() const noexcept
{
    return "(var" + UnaryExpression::get_expression()->to_string() + ")";
}

Let::Let(std::shared_ptr<Expression> _var_name, std::shared_ptr<Expression> _var_expression, std::shared_ptr<Expression> _body_expression) noexcept
    : BinaryExpression{_var_name, _var_expression}, body_expression{_body_expression}
{
    // empty
}

std::shared_ptr<Expression> Let::eval(Environment& env) const
{
    auto first_expression = this->get_left_expression()->eval(env);
    std::shared_ptr<Id> id_expression = std::dynamic_pointer_cast<Id>(first_expression);

    if (id_expression == nullptr)
        throw TypeError("let applied to non-identifier");
    
    auto sec_expression = this->get_right_expression()->eval(env);

    Environment new_env = env;
    new_env.add(id_expression->get_value(), sec_expression);

    return this->body_expression->eval(new_env);
}

std::string Let::to_string() const noexcept
{
    return "(let"
        + BinaryExpression::get_left_expression()->to_string()
        + BinaryExpression::get_right_expression()->to_string()
        + body_expression->to_string() + ")";
}

Fun::Fun(std::shared_ptr<Expression> _function_name, std::shared_ptr<Expression>_parameter_name, std::shared_ptr<Expression> _body_expression) noexcept
    : UnaryExpression{_body_expression}, function_name{_function_name}, parameter_name{_parameter_name}
{
    // empty
}

std::shared_ptr<Expression> Fun::eval(Environment& env) const
{
    auto fun_name = this->function_name->eval(env);
    auto param_name = this->parameter_name->eval(env);

    std::shared_ptr<Id> id_fun_name = std::dynamic_pointer_cast<Id>(fun_name);
    std::shared_ptr<Id> id_param_name = std::dynamic_pointer_cast<Id>(param_name);

    if (id_fun_name == nullptr || id_param_name == nullptr)
        throw TypeError("fun applied to non-identifier");
    
    std::shared_ptr<Fun> copy_fun = std::make_shared<Fun>(this->function_name, this->parameter_name, this->get_expression());
    std::shared_ptr<Closure> my_closure = std::make_shared<Closure>(env, copy_fun);

    env.add(id_fun_name->get_value(), my_closure);

    return std::make_shared<Unit>();
}

std::string Fun::to_string() const noexcept
{
    return "(fun"
        + function_name->to_string()
        + parameter_name->to_string()
        + UnaryExpression::get_expression()->to_string() + ")";
}

const std::string& Fun::get_name() const noexcept
{
    return std::dynamic_pointer_cast<Id>(function_name)->get_value();
}

const std::string Fun::get_parameter_name() const noexcept
{
    return std::dynamic_pointer_cast<Id>(parameter_name)->get_value();
}

std::shared_ptr<Expression> Fun::get_body_expression() const noexcept
{
    return UnaryExpression::get_expression();
}

std::shared_ptr<Expression> Call::eval(Environment& env) const
{
    auto fun_expression = this->get_left_expression()->eval(env);
    
    std::shared_ptr<Id> id_fun_expression = std::dynamic_pointer_cast<Id>(fun_expression);

    if (id_fun_expression == nullptr)
        throw TypeError("call applied to non-identifier");

    auto fun_name = id_fun_expression->get_value();
    auto looked_expression = env.lookup(fun_name);
    if (looked_expression == nullptr)
        throw NotFoundError("function " + fun_name + " does not exist");
    
    std::shared_ptr<Closure> closure_looked = std::dynamic_pointer_cast<Closure>(looked_expression);
    if (closure_looked == nullptr)
        throw TypeError("call applied to non-closure");

    auto new_env = closure_looked->get_environment();

    std::shared_ptr<Fun> my_closure_fun = std::dynamic_pointer_cast<Fun>(closure_looked->get_function());
            // parametro de la funcion de la closure     y argumento que corresponde al parametro de la funcion
    new_env.add(my_closure_fun->get_parameter_name(), this->get_right_expression()->eval(env));

    new_env.add(my_closure_fun->get_name(), my_closure_fun);

    return my_closure_fun->get_body_expression()->eval(new_env);
}

std::string Call::to_string() const noexcept
{
    return "(call"
        + BinaryExpression::get_left_expression()->to_string()
        + BinaryExpression::get_right_expression()->to_string() + ")";
}

std::shared_ptr<Expression> Parser::parse(std::string_view program)
{
    // TODO
    return nullptr;
}