<?xml version="1.0" encoding="utf-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
    xmlns:msxsl="urn:schemas-microsoft-com:xslt"
	xmlns:devio="http://www.technilog.com/devio" exclude-result-prefixes="msxsl"
>

	<msxsl:script language="JScript" implements-prefix="devio">
<![CDATA[
	function kafkaArray(node) {
		node.MoveNext();
		var type = Number(node.Current.Value);
		if ( type == 8 )
			return '{ "type": "array", "items": "boolean" }';
		else if ( type == 18 )
			return '{ "type": "array", "items": "float" }';
		else if ( type == 19 )
			return '{ "type": "array", "items": "double" }';
		else
			return '{ "type": "array", "items": "int" }';
	}

	function kafkaType(node) {
		node.MoveNext();
		var type = Number(node.Current.Value);
		if ( type == 8 )
			return '"boolean"';
		else if ( type == 18 )
			return '"float"';
		else if ( type == 19 )
			return '"double"';
		else if ( type == 22 )
			return '"string"';
		else
			return '"int"';
	}
]]>
</msxsl:script>

<xsl:output method="text" indent="no" encoding="iso-8859-1"/>

	<xsl:template match="/">
		<xsl:text>{
  "type": "record",
  "name": "</xsl:text>
		<xsl:value-of select="//Device/@Mnemonic" />
		<xsl:text>_record",
  "fields" : [
    { "name": "timestamp", "type": "long" }</xsl:text>
		<xsl:apply-templates />
<xsl:text>&#xa;  ]
}&#xa;</xsl:text>
	</xsl:template>

	<xsl:template match="//Others" />
	
	<xsl:template match="//IO">
		<xsl:text>,&#xa;</xsl:text>
		<xsl:text>    { "name": "</xsl:text>
		<xsl:value-of select="./@Mnemonic"/>
		<xsl:text>", "type": </xsl:text>
		<xsl:choose>
			<xsl:when test="@Type = 20" >
				<xsl:value-of select="devio:kafkaArray(./@Format)"/>
			</xsl:when>
			<xsl:otherwise>
				<xsl:value-of select="devio:kafkaType(./@Type)"/>
			</xsl:otherwise>
		</xsl:choose>
		<xsl:text> }</xsl:text>
	</xsl:template>

</xsl:stylesheet>
