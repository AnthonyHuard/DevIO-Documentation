using ArchestrA.GRAccess;
using System;
using System.Collections;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Linq.Expressions;
using System.Reflection;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading;
using System.Threading.Tasks;
using System.Xml;
using System.Xml.Linq;
using System.Xml.XPath;
using Wmhelp.XPath2;

namespace ExportWonderware
{
    class Program
    {
        static string galaxyName;
        static string modelName;
        static string configName;
        static XDocument modelDoc;
        static XDocument configDoc;

        static IGalaxy galaxy = null;
        static Stack<IInstance> instanceStack = new Stack<IInstance>();

        static string GetSwitchValue(XElement model, XElement config, Dictionary<string, string> variables, List<AnalyzeString> analyzeStrings, int lvl)
        {
            string select = GetEvaluateSelect(model, variables, lvl);
            IEnumerable valOfNodes = config.XPath2Select(select);
            var attrValue = valOfNodes.Cast<XAttribute>().FirstOrDefault()?.Value;
            if (attrValue == null)
                return "";

            var defElem = model.Element("Default");
            var caseElems = model.Elements("Case");

            foreach (var cElem in caseElems)
            {
                var testValue = cElem.Attribute("test").Value;
                if (testValue == null)
                    continue;
                if (testValue == attrValue)
                {
                    if (cElem.Elements() == null || cElem.Elements().Count() == 0)
                        return cElem.Value;

                    return GetValue(cElem, config, "", variables, analyzeStrings, lvl);
                }
            }
            if (defElem == null)
                return "";
            if (defElem.Elements() == null || defElem.Elements().Count() == 0)
                return defElem.Value;

            return GetValue(defElem, config, "", variables, analyzeStrings, lvl);
        }

        static string GetValue(XElement model, XElement config, string valName, Dictionary<string, string> variables, List<AnalyzeString> analyzeStrings, int lvl)
        {
            string value = model.Attribute("value")?.Value;
            if (value != null)
                return value;
            value = "";
            var modelElements = model.Elements();

            foreach (var inst in modelElements)
            {
                if (inst.Name == "Text")
                    value += inst.Value;
                else if (inst.Name == "Time")
                    value += DateTime.Now.ToString(inst.Attribute("format")?.Value ?? "YYYYMMddHHmmss");
                else if (inst.Name == "Switch")
                    value += GetSwitchValue(inst, config, variables, analyzeStrings, lvl);
                else if (inst.Name == "ValueOf")
                {
                    string select = GetEvaluateSelect(inst, variables, lvl);
                    IEnumerable valOfNodes = config.XPath2Select(select);
                    var attr = valOfNodes.Cast<XAttribute>().FirstOrDefault();
                    if (attr != null)
                        value += attr?.Value ?? "";
                    else
                    {
                        var elem = valOfNodes.Cast<XElement>().FirstOrDefault();
                        value += elem?.Value ?? "";
                    }
                }
                else if (inst.Name == "RegexGroup")
                {
                    int regrp;
                    if (int.TryParse(inst.Attribute("n")?.Value ?? "0", out regrp) && regrp != 0)
                    {
                        if (analyzeStrings.Count() != 0)
                        {
                            AnalyzeString an = analyzeStrings[analyzeStrings.Count() - 1];
                            if (an.Match.Success && an.Match.Value == an.Analyzed)
                            {
                                value += an.Match.Groups[regrp].Value;
                            }
                        }
                    }
                }
            }
            Console.WriteLine($"GeV: {("").PadLeft(lvl * 3)}{model.Name} {valName} = {value}");
            return value;
        }

        static PropertyInfo GetPropertyInfo(Type type, string name)
        {
            PropertyInfo propInfo = type.GetProperty(name);

            if (propInfo == null)
            {
                Type[] itfs = type.GetInterfaces();
                foreach (var itf in itfs)
                {
                    propInfo = GetPropertyInfo(itf, name);
                    if (propInfo != null)
                        return propInfo;
                }
            }

            return propInfo;
        }

        static string GetExtendedAttribute(XElement elem, XElement confItem, string attrName, Dictionary<string, string> variables, List<AnalyzeString> analyzeStrings, int lvl)
        {
            string attrValue = elem.Attribute(attrName)?.Value;
            if (attrValue == null)
            {
                var attrValueElem = elem.Element($"{elem.Name}.{attrName}");
                if (attrValueElem == null)
                    return null;

                return GetValue(attrValueElem, confItem, attrName, variables, analyzeStrings, lvl);
            }
            return attrValue;
        }

        static List<string> GetExtendedAttributeList(XElement elem, XElement confItem, string attrName, string subItem, string subItemAttribName, Dictionary<string, string> variables, List<AnalyzeString> analyzeStrings, int lvl)
        {
            string attrValue = elem.Attribute(attrName)?.Value;
            if (attrValue != null)
                return attrValue.Split(' ').ToList();

            var attrValueElem = elem.Element($"{elem.Name}.{attrName}");
            if (attrValueElem == null)
                return null;

            var result = new List<string>();
            foreach (var e in attrValueElem.Elements(subItem))
            {
                var r = GetExtendedAttribute(e, confItem, subItemAttribName, variables, analyzeStrings, lvl);
                if (r == null)
                    return null;

                result.Add(r);
            }

            return result;
        }

        static string GetEvaluateSelect(XElement instElem, Dictionary<string, string> variables, int lvl)
        {
            string select = instElem.Attribute("select")?.Value;
            if (select == null)
                return null;
            foreach (var v in variables)
            {
                select = Regex.Replace(select, "\\$[a-zA-Z_][a-zA-Z_0-9]*", m =>
                {
                    string vname = m.Value;
                    string vval;
                    string vnam = vname.Remove(0, 1);
                    if (!variables.TryGetValue(vnam, out vval))
                        vval = vname;
                    else
                        vval = "'" + vval + "'";
                    Console.WriteLine($"ExI: {("").PadLeft((lvl + 2) * 3)}{vname} => {vval}");
                    return vval;
                });
                //select.Replace("$" + v.Item1, "'" + v.Item2 + "'");
            }
            Console.WriteLine($"ExI: {("").PadLeft((lvl + 2) * 3)}{select}");
            return select;
        }

        class Attribute
        {
            public enum ModeAttribute
            {
                UpdateOrCreate,
                CreateNew,
                UpdateOnly,
            }

            public ModeAttribute Mode { get; set; }
            public string Name { get; internal set; }
            public string Type { get; internal set; }
            public List<string> Extensions { get; internal set; }
            public List<Tuple<string, string, string>> Values { get; set; }
        };

        class AnalyzeString
        {
            public string RegularExpression { get; set; }
            public string Analyzed { get; set; }
            public Match Match { get; set; }
        };

        static bool ExecuteInstruction(XElement instElem, XElement confItem, List<Tuple<string, string, string>> propertyValues, List<Attribute> attributes, Dictionary<string, string> variables, List<AnalyzeString> analyzeStrings, int lvl)
        {
            Console.WriteLine($"ExI: {("").PadLeft(lvl * 3)}{instElem.Name}");
            if (instElem.Name == "Instance")
            {
                List<Tuple<string, string, string>> localPropertyValues = new List<Tuple<string, string, string>>();
                List<Attribute> localAttributes = new List<Attribute>();
                List<AnalyzeString> localAnalyzeStrings = new List<AnalyzeString>(analyzeStrings);
                Dictionary<string, string> localVariables = new Dictionary<string, string>(variables);

                string instanceModel = GetExtendedAttribute(instElem, confItem, "model", localVariables, analyzeStrings, lvl + 2);
                string instanceName = GetExtendedAttribute(instElem, confItem, "name", localVariables, analyzeStrings, lvl + 2);
                if (instanceModel == null || instanceName == null)
                    return false;


                string[] tagnames = { instanceModel };
                IgObjects queryResult = galaxy.QueryObjectsByName(EgObjectIsTemplateOrInstance.gObjectIsTemplate, ref tagnames);
                ICommandResult cmd = galaxy.CommandResult;
                if (!cmd.Successful)
                    return false;

                ITemplate wspTemplate = (ITemplate)queryResult[1];
                IInstance wspInstance = null;
                tagnames = new string[] { instanceName };
                queryResult = galaxy.QueryObjectsByName(EgObjectIsTemplateOrInstance.gObjectIsInstance, ref tagnames);
                cmd = galaxy.CommandResult;
                if (!cmd.Successful || queryResult.count == 0)
                    wspInstance = wspTemplate.CreateInstance(instanceName, true);
                else
                    wspInstance = (IInstance)queryResult[1];
                if (wspInstance == null)
                    return false;

                foreach (var e in instElem.Elements())
                {
                    if (e.Name.ToString().StartsWith(instElem.Name + "."))
                        continue;
                    ExecuteInstruction(e, confItem, localPropertyValues, localAttributes, localVariables, localAnalyzeStrings, lvl + 1);
                }

                Console.WriteLine($"ExI: {("").PadLeft(lvl * 3)}Apply Properties");
                foreach (var pVal in localPropertyValues)
                {
                    switch (pVal.Item1)
                    {
                        case "Area": wspInstance.Area = pVal.Item2; break;
                        case "Container": wspInstance.Container = pVal.Item2; break;
                        case "ContainedName": wspInstance.ContainedName = pVal.Item2; break;
                    }
                }

                wspInstance.CheckOut();

                Console.WriteLine($"ExI: {("").PadLeft(lvl * 3)}Apply Attributes");
                IAttributes attrs = wspInstance.ConfigurableAttributes;
                foreach (var aVal in localAttributes)
                {
                    IAttribute attr = attrs[aVal.Name];
                    if (attr == null)
                    {
                        Console.WriteLine($"ExI: {("").PadLeft((lvl + 2) * 3)}AddUDA {aVal.Name} Mx{aVal.Type}");
                        MxDataType type = (MxDataType)Enum.Parse(typeof(MxDataType), "Mx" + aVal.Type ?? "String");
                        wspInstance.AddUDA(aVal.Name, type, MxAttributeCategory.MxCategoryWriteable_USC_Lockable);
                    }

                    aVal.Extensions?.ForEach(e =>
                    {
                        Console.WriteLine($"ExI: {("").PadLeft((lvl + 2) * 3)}AddExtensionPrimitive {e} {aVal.Name}");
                        wspInstance.AddExtensionPrimitive(e, aVal.Name, false);
                    });

                    attrs = wspInstance.ConfigurableAttributes;

                    foreach (var p in aVal.Values)
                    {
                        Console.WriteLine($"ExI: {("").PadLeft((lvl + 2) * 3)}{aVal.Name}.{p.Item1}.SetValue '{p.Item2}'");
                        attr = attrs[$"{aVal.Name}.{p.Item1}"];
                        if (attr != null)
                        {
                            MxValue mxv = new MxValue();
                            MxDataType type = MxDataType.MxString;
                            if (p.Item3 != null)
                                type = (MxDataType)Enum.Parse(typeof(MxDataType), "Mx" + p.Item3);
                            switch (type)
                            {
                                case MxDataType.MxBoolean:
                                    mxv.PutBoolean(bool.Parse(p.Item2));
                                    break;
                                case MxDataType.MxInteger:
                                    mxv.PutInteger(int.Parse(p.Item2));
                                    break;
                                case MxDataType.MxFloat:
                                    mxv.PutFloat(float.Parse(p.Item2));
                                    break;
                                case MxDataType.MxDouble:
                                    mxv.PutDouble(double.Parse(p.Item2));
                                    break;
                                case MxDataType.MxString:
                                case MxDataType.MxBigString:
                                default:
                                    mxv.PutString(p.Item2);
                                    break;
                            }
                            attr.SetValue(mxv);
                        }
                    }
                    Console.WriteLine($"ExI:");
                }

                wspInstance.Save();
                wspInstance.CheckIn("Check in by ExportWonderware");

                //          wspInstance.Deploy();
            }
            else if (instElem.Name == "Variable")
            {
                var vName = instElem.Attribute("name")?.Value;
                var vValue = "";
                string select = GetEvaluateSelect(instElem, variables, lvl);
                IEnumerable valOfNodes = confItem.XPath2Select(select);
                var attr = valOfNodes.Cast<XAttribute>().FirstOrDefault();
                if (attr != null)
                    vValue = attr?.Value ?? "";
                else
                {
                    var elem = valOfNodes.Cast<XElement>().FirstOrDefault();
                    vValue = elem?.Value ?? "";
                }
                if (vName == null || vValue == null)
                    return false;
                variables.Add(vName, vValue);
                Console.WriteLine($"ExI: {("").PadLeft((lvl + 2) * 3)}{vName}={vValue}");
            }
            else if (instElem.Name == "Property")
            {
                var propName = instElem.Attribute("name")?.Value;
                var propValue = GetExtendedAttribute(instElem, confItem, "value", variables, analyzeStrings, lvl + 2);
                var propType = GetExtendedAttribute(instElem, confItem, "type", variables, analyzeStrings, lvl + 2);
                if (propName == null || propValue == null)
                    return false;
                Console.WriteLine($"ExI: {("").PadLeft((lvl + 2) * 3)}Property {propName} {propType} {propValue}");
                propertyValues.Add(new Tuple<string, string, string>(propName, propValue, propType));
            }
            else if (instElem.Name == "AnalyzeString")
            {
                List<AnalyzeString> localAnalyzeStrings = new List<AnalyzeString>(analyzeStrings);

                string select = GetEvaluateSelect(instElem, variables, lvl);
                string regex = GetExtendedAttribute(instElem, confItem, "regex", variables, analyzeStrings, lvl + 2);

                string value;
                IEnumerable valOfNodes = confItem.XPath2Select(select);
                var attr = valOfNodes.Cast<XAttribute>().FirstOrDefault();
                if (attr != null)
                    value = attr?.Value ?? "";
                else
                {
                    var elem = valOfNodes.Cast<XElement>().FirstOrDefault();
                    value = elem?.Value ?? "";
                }


                AnalyzeString an = new AnalyzeString() { RegularExpression = regex, Analyzed = value, Match = Regex.Match(value, regex) };
                localAnalyzeStrings.Add(an);
                Console.WriteLine($"ExI: {("").PadLeft((lvl + 2) * 3)}AnalyzeString {an.RegularExpression} {an.Analyzed}");

                foreach (var e in instElem.Elements())
                {
                    if (e.Name.ToString().StartsWith(instElem.Name + "."))
                        continue;
                    ExecuteInstruction(e, confItem, propertyValues, attributes, variables, localAnalyzeStrings, lvl + 1);
                }
            }
            else if (instElem.Name == "UserDefinedAttribute")
            {
                Dictionary<string, string> localVariables = new Dictionary<string, string>(variables);
                List<AnalyzeString> localAnalyzeStrings = new List<AnalyzeString>(analyzeStrings);
                List<Tuple<string, string, string>> localPropertyValues = new List<Tuple<string, string, string>>();
                string attribName = GetExtendedAttribute(instElem, confItem, "name", localVariables, localAnalyzeStrings, lvl + 2);
                string attribType = GetExtendedAttribute(instElem, confItem, "type", localVariables, localAnalyzeStrings, lvl + 2);
                List<string> attribExtensions = GetExtendedAttributeList(instElem, confItem, "extensions", "Extension", "name", localVariables, localAnalyzeStrings, lvl + 2);

                foreach (var e in instElem.Elements())
                {
                    if (e.Name.ToString().StartsWith(instElem.Name + "."))
                        continue;
                    ExecuteInstruction(e, confItem, localPropertyValues, attributes, localVariables, analyzeStrings, lvl + 1);
                }

                attributes.Add(new Attribute()
                {
                    Name = attribName,
                    Type = attribType,
                    Extensions = attribExtensions,
                    Values = localPropertyValues
                });
            }
            else if (instElem.Name == "ForEach")
            {
                Dictionary<string, string> localVariables = new Dictionary<string, string>(variables);
                List<AnalyzeString> localAnalyzeStrings = new List<AnalyzeString>(analyzeStrings);
                string select = GetEvaluateSelect(instElem, localVariables, lvl);

                try
                {
                    IEnumerable foreachElements = confItem.XPath2Select(select);
                    foreach (var feItem in foreachElements) // dans config.xml
                    {
                        XElement feElem = feItem as XElement;
                        if (feElem == null)
                            continue;
                        foreach (var e in instElem.Elements())
                        {
                            if (e.Name.ToString().StartsWith(instElem.Name + "."))
                                continue;
                            ExecuteInstruction(e, feElem, propertyValues, attributes, localVariables, localAnalyzeStrings, lvl + 1);
                        }
                    }
                }
                catch (XPathException e)
                {
                    Console.WriteLine(e.Message);
                }
            }
            return true;
        }

        static void Main(string[] args)
        {
            if (args.Length < 5)
            {
                Console.WriteLine("5 Arguments needed : <galaxy name> <user name> <password> <model file> <configuration file>");
                return;
            }

            galaxyName = args[0];
            modelName = args[3];
            configName = args[4];
            string userName = args[1];
            string password = args[2];

            modelDoc = XDocument.Load(modelName);
            configDoc = XDocument.Load(configName);

            XElement rootElement = modelDoc.Root;
            XElement configRootElement = configDoc.Root;
            var instructions = rootElement.Elements();

            string nodeName = Environment.MachineName;
            GRAccessApp grAccess = new GRAccessApp();
            IGalaxies gals = grAccess.QueryGalaxies(nodeName);
            if (gals == null || grAccess.CommandResult.Successful == false)
            {
                Console.WriteLine($"Unable to get galaxies on {nodeName}");
                return;
            }

            galaxy = gals[galaxyName];
            if (galaxy == null)
            {
                Console.WriteLine($"Unable to find galaxy {galaxyName} on {nodeName}");
                return;
            }

            // log in
            galaxy.Login(userName, password);
            ICommandResult cmd = galaxy.CommandResult;
            if (!cmd.Successful)
            {
                Console.WriteLine($"Unable to log to galaxy {galaxyName} with user {userName}");
                return;
            }

            foreach (var instr in instructions) // in model.xml
            {
                List<Tuple<string, string, string>> propertyValues = new List<Tuple<string, string, string>>();
                List<Attribute> attributes = new List<Attribute>();
                Dictionary<string, string> variables = new Dictionary<string, string>();
                List<AnalyzeString> analyzeStrings = new List<AnalyzeString>();

                ExecuteInstruction(instr, configRootElement, propertyValues, attributes, variables, analyzeStrings, 0);
            }

            galaxy.Logout();
        }
    }
}
