
#pragma warning(disable: 4786)

#include <windows.h>
#include <stdio.h>
#include <string>
#include <stack>
#include <vector>

#include <boost/lexical_cast.hpp>

#include "DevIoKit.h"

#include "DevioDefineDB.h"
#include "DevioImportDvo.h"

using std::string;
using std::stack;
using std::vector;

extern S_DEVIO_DICO_MDB sDicoMDB;

enum ItpInstructions
{
    ItpConstPush,				//  0	
    ItpHandlePush,				//  1
    ItpSymbPush,				//	2
    ItpEvalHandle,				//  3	
    ItpEvalSymb,				//  4	
    ItpAssign,					//  5	
    ItpTracePush,				//  	
    ItpNulle0,					//  	
    ItpNulle1,					//  	
    ItpNulle2,					//  	

    ItpNot,						//  10	
    ItpNegate,					//  11					
    ItpNegate16,				//  12
    ItpAbs,						//  13
    ItpInteger,					//  14
    ItpNulle3,					//  	
    ItpNulle4,					//  	
    ItpNulle5,					//  	
    ItpNulle6,					//  	
    ItpNulle7,					//  	

    ItpAcos,					//	20
    ItpAsin,					//  21
    ItpAtan,					//  22
    ItpCos,						//  23
    ItpSin,						//  24
    ItpTan,						//  25
    ItpNulle8,					//  	
    ItpNulle9,					//  	
    ItpNulle10,					//  	
    ItpNulle11,					//  	

    ItpAdd,						//	30
    ItpSub,						//  31
    ItpDiv,						//  32
    ItpMul,						//	33
    ItpNulle12,					//  	
    ItpNulle13,					//  	
    ItpNulle14,					//  	
    ItpNulle15,					//  	
    ItpNulle16,					//  	
    ItpNulle17,					//  	

    ItpExp,						//  40
    ItpPow,						//  41
    ItpRac,						//  42
    ItpLog,						//  43
    ItpLog10,					//  44
    ItpNulle18,					//  	
    ItpNulle19,					//  	
    ItpNulle20,					//  	
    ItpNulle21,					//  	
    ItpNulle22,					//  	

    ItpAnd,						//  50
    ItpOr,						//  51
    ItpXor,						//  52
    ItpBit,						//  53	
    ItpNulle23,					//  	
    ItpNulle24,					//  	
    ItpNulle25,					//  	
    ItpNulle26,					//  	
    ItpNulle27,					//  	
    ItpNulle28,					//  	

    ItpBCD16,					//  60
    ItpBCD32,					//  61
    ItpPT10016,					//  62
    ItpPT10032,					//  63
    ItpGray16,					//  64
    ItpGray32,					//  65
    ItpNulle29,					//  	
    ItpNulle30,					//  	
    ItpNulle31,					//  	
    ItpNulle32,					//  	

    ItpEq,						//  70
    ItpGe,						//  71
    ItpGt,						//  72
    ItpLe,						//  73
    ItpLt,						//  74
    ItpNe,						//  75
    ItpMax,						//  76
    ItpMin,						//  77
    ItpNulle33,					//  	
    ItpNulle34,					//  	

    ItpHoroDate,				//  80
    ItpAnnee,					//  81
    ItpMois,					//  82
    ItpJour,					//  83
    ItpHeure,					//  84
    ItpMinute,					//  85
    ItpSeconde,					//  86
    ItpNulle35,					//  	
    ItpNulle36,					//  	
    ItpGetTime,					//  89	

    ItpIfCode,					//  90
    ItpStop_Si,					//  91
    ItpTqCode,					//  	
    ItpStop_Tq,					//  	
    ItpNulle37,					//  	
    ItpNulle38,					//  	
    ItpNulle39,					//  	
    ItpNulle40,					//  	
    ItpNulle41,					//  	
    ItpNulle42,					//  99	

    ItpLire,					//  100
    ItpEcrire,					//  101
    ItpState,					//  102	
    ItpAdd_mes,					//  103	
    ItpClrTrace,				//  104	
    ItpNulle43,					//  105	
    ItpAlgoState,				//  106 	
    ItpNulle44,					//  	
    ItpNulle45,					//  	
    ItpNulle46,					//  109	

    ItpRAZ,						//  110   // Counters, Chronos
    ItpCCurrent,				//  111
    ItpCSecond,					//  	
    ItpCMinute,					//  	
    ItpCHour,					//  	
    ItpCDay,					//  	
    ItpCWeek,					//  	
    ItpCMonth,					//  	
    ItpCYear,					//  	
    ItpCInfinite,				//  119	

    ItpNulle47,					//  120
    ItpNulle48,					//  121
    ItpNulle49,					//  	
    ItpNulle50,					//  	
    ItpNulle51,					//  	
    ItpNulle52,					//  	
    ItpNulle53,					//  	
    ItpNulle54,					//  	
    ItpNulle55,					//  	
    ItpNulle56,					//  129	

    ItpNulle57,					//  130
    ItpNulle58,					//  131
    ItpNulle59,					//  	
    ItpNulle60,					//  	
    ItpNulle61,					//  	
    ItpNulle62,					//  	
    ItpNulle63,					//  	
    ItpNulle64,					//  	
    ItpNulle65,					//  	
    ItpNulle66,					//  139	

    ItpNulle67,					//  140
    ItpNulle68,					//  141
    ItpNulle69,					//  	
    ItpNulle70,					//  	
    ItpNulle71,					//  	
    ItpNulle72,					//  	
    ItpNulle73,					//  	
    ItpNulle74,					//  	
    ItpNulle75,					//  	
    ItpNulle76,					//  149	

    ItpFin,						//  150	
};

static string DevIOPsdPopOperand(stack<string>& operands)
{
    string op1 = operands.top();
    operands.pop();
    int pos = op1.find(',');
    if (pos != -1)
        op1 = op1.substr(pos + 1);
    return op1;
}

static string DevIOPsdUnaryOperator(stack<string>& operands, string op)
{
    string op1 = DevIOPsdPopOperand(operands);

    return "( " + op + op1 + " )";
}

static string DevIOPsdUnaryFunction(stack<string>& operands, string fn)
{
    string op1 = DevIOPsdPopOperand(operands);

    return fn + "( " + op1 + " )";
}

static string DevIOPsdTotalizerFunction(stack<string>& operands, string op)
{
    string op1 = DevIOPsdPopOperand(operands);

    return "( " + op1 + op + " )";
}

static string DevIOPsdBinaryOperator(stack<string>& operands, string op)
{
    string op2 = DevIOPsdPopOperand(operands);
    string op1 = DevIOPsdPopOperand(operands);

    return "( " + op1 + op + op2 + " )";
}

static string DevIOPsdBinaryFunction(stack<string>& operands, string fn)
{
    string op2 = DevIOPsdPopOperand(operands);
    string op1 = DevIOPsdPopOperand(operands);

    return fn + "( " + op1 + ", " + op2 + " )";
}

static string DevIOPsdFindDicoEntry(int handle)
{
	if (handle >= sDicoMDB.ulNumRecords)
		return "#error#";

	return (char*)sDicoMDB.psDevioID[handle].aucName;
}

string DevIOPsdDecompile(string compiled)
{
	string sourceEquation;
	vector<string> instructions;
	while (!compiled.empty())
	{
		string token;
		size_t pos = compiled.find('|');
		if (pos != string::npos)
		{
			token = compiled.substr(0, pos);
			compiled.erase(0, pos+1);
		}
		else
		{
			token = compiled;
			compiled = "";
			while (token.length() && token[token.length()-1] <= ' ')
				token.erase(token.length()-1);
		}
		instructions.push_back(token);
	}

	stack<string> operands;
	bool ended = false;
    int i = 0;
    int siAlors = 0;
    int siSinon = 0;
    int siFinSi = 0;
    while (!ended)
    {
		if (i >= instructions.size())
			return "";

		int instr = boost::lexical_cast<int>(instructions[i]);
        
		switch ((ItpInstructions)instr)
		{
            case ItpConstPush:
                {
                    string c=instructions[++i];
                    if (c == "2,0")
                    {
                        c = "FALSE";
                    }
                    else if (c == "2,1")
                    {
                        c = "TRUE";
                    }
					else
					{
						int pos = c.find(',');
						if (pos != -1)
							c = c.substr(pos + 1);
					}
                    operands.push(c);
                    break;
                }
            case ItpHandlePush:
                operands.push(instructions[++i]);
                break;
            case ItpSymbPush:
                break;
            case ItpEvalHandle:
                {
                    int op = boost::lexical_cast<int>(operands.top());
                    operands.pop();
                    if (op == -1)
                        operands.push("NUM_VALUE");
                    else
                        operands.push(DevIOPsdFindDicoEntry(op));
                    break;
                }
            case ItpEvalSymb:
                break;
            case ItpAssign:
                break;
            case ItpTracePush:
                break;
            case ItpNot:
                operands.push(DevIOPsdUnaryOperator(operands, "NOT "));
                break;
            case ItpNegate:
                operands.push(DevIOPsdUnaryOperator(operands, "- "));
                break;
            case ItpNegate16:
                operands.push(DevIOPsdUnaryFunction(operands, "SIGNED16"));
                break;
            case ItpAbs:
                operands.push(DevIOPsdUnaryFunction(operands, "ABS"));
                break;
            case ItpInteger:
                break;
            case ItpAcos:
                operands.push(DevIOPsdUnaryFunction(operands, "ACOS"));
                break;
            case ItpAsin:
                operands.push(DevIOPsdUnaryFunction(operands, "ASIN"));
                break;
            case ItpAtan:
                operands.push(DevIOPsdUnaryFunction(operands, "ATAN"));
                break;
            case ItpCos:
                operands.push(DevIOPsdUnaryFunction(operands, "COS"));
                break;
            case ItpSin:
                operands.push(DevIOPsdUnaryFunction(operands, "SIN"));
                break;
            case ItpTan:
                operands.push(DevIOPsdUnaryFunction(operands, "TAN"));
                break;
            case ItpAdd:
                operands.push(DevIOPsdBinaryOperator(operands, " + "));
                break;
            case ItpSub:
                operands.push(DevIOPsdBinaryOperator(operands, " - "));
                break;
            case ItpDiv:
                operands.push(DevIOPsdBinaryOperator(operands, " / "));
                break;
            case ItpMul:
                operands.push(DevIOPsdBinaryOperator(operands, " * "));
                break;
            case ItpExp:
                operands.push(DevIOPsdUnaryFunction(operands, "EXP"));
                break;
            case ItpPow:
                operands.push(DevIOPsdBinaryOperator(operands, " ^ "));
                break;
            case ItpRac:
                operands.push(DevIOPsdUnaryFunction(operands, "RACINE"));
                break;
            case ItpLog:
                operands.push(DevIOPsdUnaryFunction(operands, "LOG"));
                break;
            case ItpLog10:
                operands.push(DevIOPsdUnaryFunction(operands, "LOG10"));
                break;
            case ItpAnd:
                operands.push(DevIOPsdBinaryOperator(operands, " AND "));
                break;
            case ItpOr:
                operands.push(DevIOPsdBinaryOperator(operands, " OR "));
                break;
            case ItpXor:
                operands.push(DevIOPsdBinaryOperator(operands, " XOR "));
                break;
            case ItpBit:
                break;
            case ItpBCD16:
                break;
            case ItpBCD32:
                break;
            case ItpPT10016:
                break;
            case ItpPT10032:
                break;
            case ItpGray16:
                break;
            case ItpGray32:
                break;
            case ItpEq:
                operands.push(DevIOPsdBinaryOperator(operands, " == "));
                break;
            case ItpGe:
                operands.push(DevIOPsdBinaryOperator(operands, " >= "));
                break;
            case ItpGt:
                operands.push(DevIOPsdBinaryOperator(operands, " > "));
                break;
            case ItpLe:
                operands.push(DevIOPsdBinaryOperator(operands, " <= "));
                break;
            case ItpLt:
                operands.push(DevIOPsdBinaryOperator(operands, " < "));
                break;
            case ItpNe:
                operands.push(DevIOPsdBinaryOperator(operands, " <> "));
                break;
            case ItpMax:
                operands.push(DevIOPsdBinaryFunction(operands, "MAX"));
                break;
            case ItpMin:
                operands.push(DevIOPsdBinaryFunction(operands, "MIN"));
                break;
            case ItpHoroDate:
                break;
            case ItpAnnee:
                break;
            case ItpMois:
                break;
            case ItpJour:
                break;
            case ItpHeure:
                break;
            case ItpMinute:
                break;
            case ItpSeconde:
                break;
            case ItpGetTime:
                break;
            case ItpIfCode:
                siAlors = boost::lexical_cast<int>(instructions[++i]);
                siSinon = boost::lexical_cast<int>(instructions[++i]);
                siFinSi = boost::lexical_cast<int>(instructions[++i]);
                break;
            case ItpStop_Si:
                if (i+1 == siFinSi)
                {
                    string op3 = DevIOPsdPopOperand(operands);
                    string op2 = DevIOPsdPopOperand(operands);
                    string op1 = DevIOPsdPopOperand(operands);
                    operands.push("IF " + op1 + " THEN = " + op2 + " ELSE = " + op3 + " ENDIF");
                }
                break;
            case ItpTqCode:
                break;
            case ItpStop_Tq:
                break;
            case ItpLire:
                break;
            case ItpEcrire:
                break;
            case ItpState:
                break;
            case ItpAdd_mes:
                break;
            case ItpClrTrace:
                break;
            case ItpAlgoState:
                break;
            case ItpRAZ:
                break;
            case ItpCCurrent:
				operands.push(DevIOPsdTotalizerFunction(operands, ".current"));
                break;
            case ItpCSecond:
				operands.push(DevIOPsdTotalizerFunction(operands, ".second"));
                break;
            case ItpCMinute:
				operands.push(DevIOPsdTotalizerFunction(operands, ".minute"));
                break;
            case ItpCHour:
				operands.push(DevIOPsdTotalizerFunction(operands, ".hour"));
                break;
            case ItpCDay:
				operands.push(DevIOPsdTotalizerFunction(operands, ".day"));
                break;
            case ItpCWeek:
				operands.push(DevIOPsdTotalizerFunction(operands, ".week"));
                break;
            case ItpCMonth:
				operands.push(DevIOPsdTotalizerFunction(operands, ".month"));
                break;
            case ItpCYear:
				operands.push(DevIOPsdTotalizerFunction(operands, ".year"));
                break;
            case ItpCInfinite:
				operands.push(DevIOPsdTotalizerFunction(operands, ".infinite"));
                break;
            case ItpFin:
                sourceEquation = operands.top();
											
				if( sourceEquation.substr(0,2) == "( " && sourceEquation.substr(sourceEquation.length() - 2, 2) == " )" )
					sourceEquation = sourceEquation.substr( 2, sourceEquation.length() - 4 );

                if (sourceEquation.find('=') == string::npos)
                    sourceEquation = "= " + sourceEquation;

                ended = true;
                break;
            default:
                break;
        }

		i += 1;
	}

	return sourceEquation;
}
