<?xml version="1.0" encoding="utf-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
    xmlns:msxsl="urn:schemas-microsoft-com:xslt"
	xmlns:devio="http://www.technilog.com/devio" exclude-result-prefixes="msxsl"
>

	<msxsl:script language="JScript" implements-prefix="devio">
<![CDATA[
	var counter = 0;
	function nodeCounter() {
		counter = counter + 1;
		return counter;
	}
]]>
</msxsl:script>

<xsl:output method="text" indent="no" encoding="iso-8859-1"/>

	<xsl:template match="/">
		<xsl:text>&lt;Mapping DevIO="timestamp" Avro="0" /&gt;&#xa;</xsl:text>
		<xsl:apply-templates />
	</xsl:template>

	<xsl:template match="//Others" />
	
	<xsl:template match="//IO">
		<xsl:text>&lt;Mapping DevIO="</xsl:text>
		<xsl:value-of select="./@Mnemonic"/>
		<xsl:text>" Avro="</xsl:text>
		<xsl:value-of select="devio:nodeCounter()"/>
		<xsl:text>" /&gt;&#xa;</xsl:text>
	</xsl:template>

</xsl:stylesheet>
