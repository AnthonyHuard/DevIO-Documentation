<?xml version="1.0" encoding="utf-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
    xmlns:msxsl="urn:schemas-microsoft-com:xslt"
	xmlns:devio="http://www.technilog.com/devio" exclude-result-prefixes="msxsl"
>

	<msxsl:script language="JScript" implements-prefix="devio">
<![CDATA[
	function decToHex(dec) {
		var hex = Number(dec).toString(16);
		while (hex.length < 2) {
			hex = "0" + hex;
		}
		return hex.toUpperCase();
	}
	function numeroVoie(node,node2) {
		node.MoveNext();
    var add = node.Current.Value;
    while((add != (Number(add)).toString(10))&&
          (add.length))
    {
      add = add.substr(1);
    }
    if(!add.length)
    {
      node2.MoveNext();
      add = node2.Current.Value;
      while((add != (Number(add)).toString(10))&&
          (add.length))
      {
        add = add.substr(1);
      }
    }
    while (add.length < 5) {
			add = "0" + add;
		}
		return add;
	}
  
  function isPair(node) {
	 node.MoveNext();
   var nombre = node.Current.Value;
	 if(nombre/2 == Math.round(nombre/2))
   {
      return 1;
   }
   else
   {
      return 0;
   }
   return;
	}
  function calcloiTransformation(node,ntype) {
    node.MoveNext();    
    var parmeter = node.Current.Value;
    ntype.MoveNext();
    var type = ntype.Current.Value;
    if(type == "8")
      return "";
    if(parmeter)
      return "3";
    else
      return "3";
  }
  function calcCoeffA(node,ntype) {
		node.MoveNext();
    var parmeter = node.Current.Value;
    ntype.MoveNext();
    var type = ntype.Current.Value;
    if(type == "8")
      return "";
    if(parmeter)
    {
        var O = parmeter.IndexOf("-O ");
        var E = parmeter.IndexOf("-E ");
        var N = parmeter.IndexOf("-N ");
        var X = parmeter.IndexOf("-X ");
        if(X >= 0 & N >=0 & E >= 0)
        {
          var nO;
          if(O >= 0)
            nO = Number(parmeter.substring(O+3,E-1));
          else
            nO = 0;
          var nE = Number(parmeter.substring(E+3,N-1));
          var nN = Number(parmeter.substring(N+3,X-1));
          var nX = Number(parmeter.substring(X+3));
          if((nE != nO) & (nX != nN) )
          {              
              var coefA = (nE - nO) /( nX - nN);        
              return coefA.toString();
          }
        }
    }
    return "1";
	}
  function calcCoeffB(node,ntype) {
		node.MoveNext();
    var parmeter = node.Current.Value;
    ntype.MoveNext();
    var type = ntype.Current.Value;
    if(type == "8")
      return "";
    if(parmeter)
    {
      var O = parmeter.IndexOf("-O ");
      var E = parmeter.IndexOf("-E ");
      var N = parmeter.IndexOf("-N ");
      var X = parmeter.IndexOf("-X ");
      if(X >= 0 & N >=0 & E >= 0)
      {
          var nO;
          if(O >= 0)
            nO = Number(parmeter.substring(O+3,E-1));
          else
            nO = 0;
          var nE = Number(parmeter.substring(E+3,N-1));
          var nN = Number(parmeter.substring(N+3,X-1));
          var nX = Number(parmeter.substring(X+3));
          if((nE != nO) & (nX != nN) )
          {              
              var coefdA = (nX - nN) /(nE - nO);
              var coefB = ((nX + nN) - (coefdA*(nE + nO)))/2;           
              return coefB.toString();
          }
       }
    }
    return "0";
	}
  function calcValeurPt1Lerne(node,ntype) {
    node.MoveNext();
    var parmeter = node.Current.Value;
    ntype.MoveNext();
    var type = ntype.Current.Value;
    if(type == "8")
      return "";
    if(parmeter)
    {
      var N = parmeter.IndexOf("-N ");
      var X = parmeter.IndexOf("-X ");
      if(X >= 0 & N >=0 )
      {    
          var nN = Number(parmeter.substring(N+3,X-1));       
          return nN.toString();      
      }
    }
    return "0";
  }
  function calcValeurPt2Lerne(node,ntype) {
    node.MoveNext();
    var parmeter = node.Current.Value;
    ntype.MoveNext();
    var type = ntype.Current.Value;
    if(type == "8")
      return "";
    if(parmeter)
    {
      var X = parmeter.IndexOf("-X ");
      if(X >= 0)
      {    
          var nX = Number(parmeter.substring(X+3));       
          return nX.toString();      
      }
    }
    return "1";
  }
  function testMnemoLerne(node,string) {
    node.MoveNext();
    var mnemo = node.Current.Value;
    if(mnemo)
    {
      var i = mnemo.lastIndexOf(string);
      if(i > 0)
      {
        var suffix = mnemo.substring(i);
        if(suffix.length > 3)
        {
           suffix = suffix.substring(3);
           var num = Number(suffix);
           if(suffix == num.toString(10))
              return 1;
        }
      }
    }
    return 0;
  }
  function testMnemo(node){
    
     if(testMnemoLerne(node,'_TS'))
        return 1;
     else if(testMnemoLerne(node,'_TM'))
        return 1;
     else if(testMnemoLerne(node,'_TL'))
        return 1;
     else if(testMnemoLerne(node,'_TC'))
        return 1;
     else if(testMnemoLerne(node,'_TR'))
        return 1;
     else if(testMnemoLerne(node,'_TH'))
        return 1;
     else if(testMnemoLerne(node,'_TI'))
        return 1;
    return 0;
  }
]]>
</msxsl:script>

<xsl:output method="text" indent="no" encoding="iso-8859-1"/>

	<xsl:template match="/">
		<xsl:text>#type2;sat.numTel;insta.description;sat.code;numVoie;codeFct;nom;tor.signification0;tor.signification1;torN0;torN1;tor.messAlarmeNum;tor.messAlarmeTxt;ana.loiTransformation;ana.coeffA;ana.coeffB;ana.unite;ana.valeurMin;ana.valeurMax;ana.valeurPt1Lerne;ana.valeurPt2Lerne;ana.seuilBas;ana.seuilHaut;ana.nbDecimales;topFde;topPda;topEmission;topMinitel;topFdePrinter;sat.froIdtf;insta.messageAlarme;insta.topFde;insta.topPda;insta.topEmission;insta.topMinitel;insta.topFdePrinter;topTendance;loiStockage;tor.tempoAstreinte;tor.contactAlarme;tor.delaiReactivationAlarme;tor.tempoAlarme;tor.delaiSurvRafr;ana.parametreLoiStockage;ana.formule;expIdtf;insta.archivageHeure;insta.archivageFrequence;insta.archivageJourMois;insta.archivageJourSemaine;insta.archivageEtat</xsl:text>
		<xsl:text>&#xa;</xsl:text>
		<xsl:apply-templates select="//Blocks/IO" />
	</xsl:template>

	<xsl:template match="//Blocks/IO">
    <xsl:choose>
      <xsl:when test="devio:testMnemo(@Mnemonic)">
		    <xsl:variable name="Address" select="@Address" />
		    <!-- #type2; -->
		    <xsl:text>2;</xsl:text>
		    <!-- sat.numTel; -->
		    <xsl:value-of select="//Equipement/@NumeroTelephone" />
		    <xsl:text>;</xsl:text>
		    <!-- insta.description; -->
        <xsl:choose>
          <xsl:when test="//Equipement/@Description">
            <xsl:value-of select="//Equipement/@Description"/>
          </xsl:when>
          <xsl:otherwise>
            <xsl:value-of select="//Equipement/@Modele"/>
          </xsl:otherwise>
        </xsl:choose>
		    <xsl:text>;</xsl:text>
		    <!-- sat.code; -->
		    <xsl:value-of select="//Equipement/@Mnemonic" />
		    <xsl:text>;</xsl:text>
		    <!-- numVoie; -->
		    <xsl:value-of select="devio:numeroVoie(./@Address,./@Mnemonic)"/>
		    <xsl:text>;</xsl:text>
		    <!-- codeFct; -->
		    <xsl:choose>
			    <xsl:when test="devio:testMnemoLerne(@Mnemonic,'_TS')">
				    <xsl:text>01</xsl:text>
			    </xsl:when>
			    <xsl:when test="devio:testMnemoLerne(@Mnemonic,'_TM')">
				    <xsl:text>0B</xsl:text>
			    </xsl:when>
			    <xsl:when test="devio:testMnemoLerne(@Mnemonic,'_TL')">
				    <xsl:text>0C</xsl:text>
			    </xsl:when>
			    <xsl:when test="devio:testMnemoLerne(@Mnemonic,'_TC')">
				    <xsl:text>0J</xsl:text>
			    </xsl:when>
			    <xsl:when test="devio:testMnemoLerne(@Mnemonic,'_TR')">
				    <xsl:text>0Y</xsl:text>
			    </xsl:when>
			    <xsl:when test="devio:testMnemoLerne(@Mnemonic,'_TH')">
				    <xsl:text>0a</xsl:text>
			    </xsl:when>
			    <xsl:when test="devio:testMnemoLerne(@Mnemonic,'_TI')">
				    <xsl:text>0A</xsl:text>
			    </xsl:when>
			    <xsl:otherwise>
				    <xsl:text>xx</xsl:text>
			    </xsl:otherwise>
		    </xsl:choose>
		    <xsl:text>;</xsl:text>
		    <!-- nom; -->
		    <!-- xsl:value-of select="@Mnemonic" / -->
		    <xsl:value-of select="@Description" />
		    <xsl:text>;</xsl:text>
		    <!-- tor.signification0; -->
        <xsl:choose>
          <xsl:when test="//ESLogiques/IO[@Numero=$Address]/@SuffixeEtat0">
            <xsl:value-of select="//ESLogiques/IO[@Numero=$Address]/@SuffixeEtat0"/>
          </xsl:when>
          <xsl:when test="devio:testMnemoLerne(@Mnemonic,'_TC')">
            <xsl:text>ARRET</xsl:text>
          </xsl:when>
          <xsl:when test="devio:testMnemoLerne(@Mnemonic,'_TS')">
            <xsl:text>NORMAL</xsl:text>
          </xsl:when>
        </xsl:choose>
		    <xsl:text>;</xsl:text>
		    <!-- tor.signification1; -->
        <xsl:choose>
          <xsl:when test="//ESLogiques/IO[@Numero=$Address]/@SuffixeEtat1">
            <xsl:value-of select="//ESLogiques/IO[@Numero=$Address]/@SuffixeEtat1"/>
          </xsl:when>
          <xsl:when test="devio:testMnemoLerne(@Mnemonic,'_TC')">
            <xsl:text>MARCHE</xsl:text>
          </xsl:when>
          <xsl:when test="devio:testMnemoLerne(@Mnemonic,'_TS')">
            <xsl:text>DEFAUT</xsl:text>
          </xsl:when>
        </xsl:choose>
		    <xsl:text>;</xsl:text>
		    <!-- torN0; -->
		    <xsl:text>;</xsl:text>
		    <!-- torN1; -->
		    <xsl:text>;</xsl:text>
		    <!-- tor.messAlarmeNum; -->
		    <xsl:text>;</xsl:text>
		    <!-- tor.messAlarmeTxt; -->
		    <xsl:text>;</xsl:text>
		    <!-- ana.loiTransformation; -->
        <xsl:value-of select="devio:calcloiTransformation(./@Parameters,./@Type)"/>
		    <xsl:text>;</xsl:text>
		    <!-- ana.coeffA; -->
		    <!--<xsl:value-of select="//ESAnalogiques/IO[@Numero=$Address]/@Minimum"/>-->
        <xsl:value-of select="devio:calcCoeffA(./@Parameters,./@Type)"/>
		    <xsl:text>;</xsl:text>
		    <!-- ana.coeffB; -->
		    <!--<xsl:value-of select="//ESAnalogiques/IO[@Numero=$Address]/@Maximum"/>-->
        <xsl:value-of select="devio:calcCoeffB(./@Parameters,./@Type)"/>  
		    <xsl:text>;</xsl:text>
		    <!-- ana.unite; -->
		    <xsl:value-of select="//ESAnalogiques/IO[@Numero=$Address]/@Unites"/>
		    <xsl:text>;</xsl:text>
		    <!-- ana.valeurMin; -->
		    <xsl:text>;</xsl:text>
		    <!-- ana.valeurMax; -->
		    <xsl:text>;</xsl:text>
		    <!-- ana.valeurPt1Lerne; -->
        <xsl:value-of select="devio:calcValeurPt1Lerne(./@Parameters,./@Type)"/>
		    <xsl:text>;</xsl:text>
		    <!-- ana.valeurPt2Lerne; -->
        <xsl:value-of select="devio:calcValeurPt2Lerne(./@Parameters,./@Type)"/>
		    <xsl:text>;</xsl:text>
		    <!-- ana.seuilBas; -->
		    <xsl:text>;</xsl:text>
		    <!-- ana.seuilHaut; -->
		    <xsl:text>;</xsl:text>
		    <!-- ana.nbDecimales; -->
		    <xsl:text>;</xsl:text>
		    <!-- topFde; -->
		    <xsl:text>;</xsl:text>
		    <!-- topPda; -->
		    <xsl:text>;</xsl:text>
		    <!-- topEmission; -->
		    <xsl:text>;</xsl:text>
		    <!-- topMinitel; -->
		    <xsl:text>;</xsl:text>
		    <!-- topFdePrinter; -->
		    <xsl:text>;</xsl:text>
		    <!-- sat.froIdtf; -->
		    <xsl:text>30;</xsl:text>
		    <!-- insta.messageAlarme; -->
		    <xsl:text>;</xsl:text>
		    <!-- insta.topFde; -->
		    <xsl:text>;</xsl:text>
		    <!-- insta.topPda; -->
		    <xsl:text>;</xsl:text>
		    <!-- insta.topEmission; -->
		    <xsl:text>;</xsl:text>
		    <!-- insta.topMinitel; -->
		    <xsl:text>;</xsl:text>
		    <!-- insta.topFdePrinter; -->
		    <xsl:text>;</xsl:text>
		    <!-- topTendance; -->
		    <xsl:text>;</xsl:text>
		    <!-- loiStockage; -->
		    <xsl:text>;</xsl:text>
		    <!-- tor.tempoAstreinte; -->
		    <xsl:text>;</xsl:text>
		    <!-- tor.contactAlarme; -->
		    <xsl:text>;</xsl:text>
		    <!-- tor.delaiReactivationAlarme; -->
		    <xsl:text>;</xsl:text>
		    <!-- tor.tempoAlarme; -->
		    <xsl:text>;</xsl:text>
		    <!-- tor.delaiSurvRafr; -->
		    <xsl:text>;</xsl:text>
		    <!-- ana.parametreLoiStockage; -->
		    <xsl:text>;</xsl:text>
		    <!-- ana.formule; -->
		    <xsl:text>;</xsl:text>
		    <!-- expIdtf; -->
		    <xsl:text>;</xsl:text>
		    <!-- insta.archivageHeure; -->
		    <xsl:text>;</xsl:text>
		    <!-- insta.archivageFrequence; -->
		    <xsl:text>;</xsl:text>
		    <!-- insta.archivageJourMois; -->
		    <xsl:text>;</xsl:text>
		    <!-- insta.archivageJourSemaine; -->
		    <xsl:text>;</xsl:text>
		    <!-- insta.archivageEtat -->
		    <xsl:text>&#xa;</xsl:text>
      </xsl:when>
    </xsl:choose>
	</xsl:template>

</xsl:stylesheet>
