<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
	xmlns:msxsl="urn:schemas-microsoft-com:xslt"
	xmlns:devio="http://www.technilog.com/devio" >

<msxsl:script language="JScript" implements-prefix="devio">
<![CDATA[
	function splitMnemo(mnemonic) {
		var newMnemo = '';
		while ( mnemonic.length > 20 ) {
			var p = mnemonic.indexOf('_');
			if ( p != -1 ) {
				if (newMnemo.length != 0 ) {
					newMnemo += '.';
				}
				newMnemo += mnemonic.substr(0,p);
				mnemonic = mnemonic.substr(p+1);
			} else {
				break;
			}
		}
		if ( mnemonic.length != 0 ) {
			if (newMnemo.length != 0 ) {
				newMnemo += '.';
			}
			newMnemo += mnemonic;
		}
		return newMnemo;
	}
	function transformMnemo(node) {
		return "" + transformMnemoWithSuffix(node,'#######', '');
	}
	function transformMnemoWithSuffix(node,sfxi,sfxo) {
		node.MoveNext();
		var mnemonic = node.Current.Value;
		var p = mnemonic.lastIndexOf(sfxi);
		if ( p != -1 ) {
			mnemonic = mnemonic.substr(0,p) + sfxo;
		}
		return "" + splitMnemo(mnemonic);
	}
	function transformMnemoWithPrefix(node,pfxi,pfxo) {
		node.MoveNext();
		var mnemonic = node.Current.Value;
		var p = mnemonic.indexOf(pfxi);
		if ( p == 0 ) {
			mnemonic = pfxo + mnemonic.substr(pfxi.length);
		}
		return "" + splitMnemo(mnemonic);
	}
]]>
</msxsl:script>

  <xsl:output encoding="UTF-8" standalone="yes" indent="yes" method="xml" />

  <xsl:template match="/DevioDbUpdate">
    <Import>
      <Group customref="OPC configuration">
        <Collection type="OpcServers">
          <Item id="DEVIO_OPC">
            <Property id="OpcServerProgId">DEVIOSRV.OPCServer.58</Property>
            <Property id="Description">DevI/O OPC Server</Property>
            <Property id="NetworkNodeName"></Property>
          </Item>
        </Collection>
        <Collection type="OpcGroups" id="DEVIO_OPC">
          <Item id="GR1S">
            <Property id="Description"></Property>
            <Property id="UpdateRate">0</Property>
          </Item>
        </Collection>
      </Group>

      <Group customref="variables configuration">
        <Collection type="Branches">
          <Item>
            <xsl:attribute name="id">
              <xsl:value-of select="Device/@Mnemonic"/>
            </xsl:attribute>
          </Item>
          <Item id="BUILTIN"></Item>
          <Item id="ALARM"></Item>
        </Collection>
        <Collection type="Variables">
		  <xsl:attribute name="id">
            <xsl:value-of select="Device/@Mnemonic"/>
          </xsl:attribute>
          <xsl:apply-templates select="/DevioDbUpdate/Device/AllBlocks/Blocks/IO/@Mnemonic[not(contains(.,'_A_H')) and not(contains(.,'_ALM')) and not(starts-with(.,'ALARM_')) and not(starts-with(.,'A_')) and not(starts-with(.,'HA_'))]"/>
		  <xsl:apply-templates select="/DevioDbUpdate/Device/NoBlocks/IO/@Mnemonic[not(contains(.,'_A_H')) and not(contains(.,'_ALM')) and not(starts-with(.,'ALARM_')) and not(starts-with(.,'A_')) and not(starts-with(.,'HA_'))]"/>
        </Collection>
        <Collection type="Variables">
          <xsl:attribute name="id">
            <xsl:value-of select="concat(Device/@Mnemonic,'.ALARM')"/>
          </xsl:attribute>
          <xsl:apply-templates select="/DevioDbUpdate/Device/AllBlocks/Blocks/IO/@Mnemonic[contains(.,'_A_H') or contains(.,'_ALM') or starts-with(.,'ALARM_') or starts-with(.,'A_') or starts-with(.,'HA_')]"/>
		  <xsl:apply-templates select="/DevioDbUpdate/Device/AllBlocks/Blocks[contains(@Mnemonic,'BLOC_ALARMS')]/IO"/>
        </Collection>
        <Collection type="Variables">
          <xsl:attribute name="id">
            <xsl:value-of select="concat(Device/@Mnemonic,'.BUILTIN')"/>
          </xsl:attribute>
          <Item id="_State">
            <Property id="Source">3</Property>
            <Property id="Type">2</Property>
            <Property id="Description">_State</Property>
            <Property id="OPC_Server">DEVIO_OPC</Property>
            <Property id="OPC_Group">GR1S</Property>
            <Property id="OPC_ItemId">
              <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,'._State')"/>
            </Property>
          </Item>
          <Item id="_CNX_CMD">
            <Property id="Source">3</Property>
            <Property id="Type">1</Property>
            <Property id="Description">_CNX_CMD</Property>
            <Property id="OPC_Server">DEVIO_OPC</Property>
            <Property id="OPC_Group">GR1S</Property>
            <Property id="Command">1</Property>
            <Property id="Log0_1">1</Property>
            <Property id="Log1_0">1</Property>
            <Property id="OPC_ItemId">
              <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,'._CNX_CMD')"/>
            </Property>
          </Item>
          <Item id="_CNX_IN">
            <Property id="Source">3</Property>
            <Property id="Type">1</Property>
            <Property id="Description">_CNX_IN</Property>
            <Property id="OPC_Server">DEVIO_OPC</Property>
            <Property id="OPC_Group">GR1S</Property>
            <Property id="Log0_1">1</Property>
            <Property id="Log1_0">1</Property>
            <Property id="OPC_ItemId">
              <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,'._CNX_IN')"/>
            </Property>
          </Item>
          <Item id="_CNX_OUT">
            <Property id="Source">3</Property>
            <Property id="Type">1</Property>
            <Property id="Description">_CNX_OUT</Property>
            <Property id="OPC_Server">DEVIO_OPC</Property>
            <Property id="OPC_Group">GR1S</Property>
            <Property id="Log0_1">1</Property>
            <Property id="Log1_0">1</Property>
            <Property id="OPC_ItemId">
              <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,'._CNX_OUT')"/>
            </Property>
          </Item>
          <Item id="_CNX">
            <Property id="Source">3</Property>
            <Property id="Type">1</Property>
            <Property id="Description">_CNX</Property>
            <Property id="OPC_Server">DEVIO_OPC</Property>
            <Property id="OPC_Group">GR1S</Property>
            <Property id="Log0_1">1</Property>
            <Property id="Log1_0">1</Property>
            <Property id="OPC_ItemId">
              <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,'._CNX')"/>
            </Property>
          </Item>
          <Item id="_Polling">
            <Property id="Source">3</Property>
            <Property id="Type">1</Property>
            <Property id="Description">_Polling</Property>
            <Property id="OPC_Server">DEVIO_OPC</Property>
            <Property id="OPC_Group">GR1S</Property>
            <Property id="Command">1</Property>
            <Property id="Log0_1">1</Property>
            <Property id="Log1_0">1</Property>
            <Property id="OPC_ItemId">
              <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,'._Polling')"/>
            </Property>
          </Item>
          <Item id="_IOCTRL">
            <Property id="Source">3</Property>
            <Property id="Type">2</Property>
            <Property id="Description">_IOCTRL</Property>
            <Property id="OPC_Server">DEVIO_OPC</Property>
            <Property id="OPC_Group">GR1S</Property>
            <Property id="Command">1</Property>
            <Property id="OPC_ItemId">
              <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,'._IOCTRL')"/>
            </Property>
          </Item>
          <Item id="_IOCTRL_STATE">
            <Property id="Source">3</Property>
            <Property id="Type">2</Property>
            <Property id="Description">_IOCTRL_STATE</Property>
            <Property id="OPC_Server">DEVIO_OPC</Property>
            <Property id="OPC_Group">GR1S</Property>
            <Property id="OPC_ItemId">
              <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,'._IOCTRL_STATE')"/>
            </Property>
          </Item>
        </Collection>
      </Group>
<!--
      <Group customref="Tendances">
        <Collection type="Trends_Database" id="U_DEVIO">
          <xsl:apply-templates select="/DevioDbUpdate/Device/AllHistoricals/Historical/HistoricLink/@Mnemonic[not(contains(.,'_ALM')) and not(contains(.,'ALARM_')) and not(contains(.,'A_')) ]"/>
        </Collection>
      </Group>
-->
    </Import>
  </xsl:template>

  <xsl:template match="text()"></xsl:template>
  
  <xsl:template match="/DevioDbUpdate/Device/AllBlocks/Blocks/IO/@Mnemonic[not(contains(.,'_A_H')) and not(contains(.,'_ALM')) and not(starts-with(.,'ALARM_')) and not(starts-with(.,'A_')) and not(starts-with(.,'HA_'))]">
	<xsl:choose>
		<xsl:when test="../../@Mnemonic != 'BLOC_ALARMS'">
			<Item>
			  <xsl:attribute name="id">
				<xsl:value-of select="devio:transformMnemo(../@Mnemonic)" />
			  </xsl:attribute>
			  <Property id="Source">3</Property>
			  <Property id="Type">
				<xsl:choose>
				  <xsl:when test="../@Type = '8'">1</xsl:when>
				  <xsl:when test="../@Type = '20'">3</xsl:when>
				  <xsl:otherwise>2</xsl:otherwise>
				</xsl:choose>
			  </Property>
			  <Property id="Description">
				<xsl:value-of select="../@Description"/>
			  </Property>
			  <xsl:choose>
				<xsl:when test="../@Type = '8'">
				   <Property id="Log0_1">1</Property>
				   <Property id="Log1_0">1</Property>	  	
				</xsl:when>
				<xsl:when test="../@Type != '8' or ../@Type != '20'">	
				   <Property id="MaximumValue">65535</Property>
				   <Property id="MinimumValue">-65535</Property>	  	
				</xsl:when>
				<xsl:otherwise></xsl:otherwise>
			  </xsl:choose>
			  <Property id="OPC_Server">DEVIO_OPC</Property>
			  <Property id="OPC_Group">GR1S</Property>
			  <Property id="OPC_ItemId">
				<xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,concat('.',../@Mnemonic))"/>
			  </Property>
			  <Property id="Alarm">0</Property>
			  <Property id="Command">
				<xsl:choose>
				  <xsl:when test="../@IOType = '1' or ../@IOType = '2'">1</xsl:when>
				  <xsl:otherwise>0</xsl:otherwise>
				</xsl:choose>
			  </Property>
			</Item>
		</xsl:when>
	</xsl:choose>	
  </xsl:template>
  
  <xsl:template match="/DevioDbUpdate/Device/NoBlocks/IO/@Mnemonic[not(contains(.,'_A_H')) and not(contains(.,'_ALM')) and not(starts-with(.,'ALARM_')) and not(starts-with(.,'A_')) and not(starts-with(.,'HA_'))]">
    <Item>
      <xsl:attribute name="id">
        <xsl:value-of select="devio:transformMnemo(../@Mnemonic)" />
      </xsl:attribute>
      <Property id="Source">3</Property>
      <Property id="Type">
        <xsl:choose>
          <xsl:when test="../@Type = '8'">1</xsl:when>
          <xsl:when test="../@Type = '20'">3</xsl:when>
          <xsl:otherwise>2</xsl:otherwise>
        </xsl:choose>
      </Property>
      <Property id="Description">
        <xsl:value-of select="../@Description"/>
      </Property>
      <xsl:choose>
        <xsl:when test="../@Type = '8'">
      	   <Property id="Log0_1">1</Property>
      	   <Property id="Log1_0">1</Property>	  	
	</xsl:when>
	<xsl:when test="../@Type != '8' or ../@Type != '20'">	
      	   <Property id="MaximumValue">65535</Property>
      	   <Property id="MinimumValue">-65535</Property>	  	
	</xsl:when>
        <xsl:otherwise></xsl:otherwise>
      </xsl:choose>
      <Property id="OPC_Server">DEVIO_OPC</Property>
      <Property id="OPC_Group">GR1S</Property>
      <Property id="OPC_ItemId">
        <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,concat('.',../@Mnemonic))"/>
      </Property>
      <Property id="Alarm">0</Property>
      <Property id="Command">
        <xsl:choose>
          <xsl:when test="../@IOType = '1' or ../@IOType = '2'">1</xsl:when>
          <xsl:otherwise>0</xsl:otherwise>
        </xsl:choose>
      </Property>
    </Item>
  </xsl:template>
  
  <xsl:template match="/DevioDbUpdate/Device/AllBlocks/Blocks[contains(@Mnemonic,'BLOC_ALARMS')]/IO">
    <Item>
	  <xsl:attribute name="id">
		<xsl:value-of select="devio:transformMnemo(@Mnemonic)" />
	  </xsl:attribute>
	  <Property id="Source">3</Property>
	  <Property id="Type">
		<xsl:choose>
		  <xsl:when test="@Type = '8'">1</xsl:when>
		  <xsl:when test="@Type = '20'">3</xsl:when>
		  <xsl:otherwise>2</xsl:otherwise>
		</xsl:choose>
	  </Property>
	  <Property id="Description">
		<xsl:value-of select="@Description"/>
	  </Property>
	  <xsl:choose>
		<xsl:when test="@Type = '8'">
		   <Property id="Log0_1">1</Property>
		   <Property id="Log1_0">1</Property>	  
		   <Property id="AlarmActiveAt1">1</Property>	  
		</xsl:when>
	  </xsl:choose>
	  <Property id="OPC_Server">DEVIO_OPC</Property>
	  <Property id="OPC_Group">GR1S</Property>
	  <Property id="OPC_ItemId">
		<xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,concat('.',@Mnemonic))"/>
	  </Property>
	  <Property id="Alarm">1</Property>	
    </Item>
  </xsl:template>

  <xsl:template match="/DevioDbUpdate/Device/AllBlocks/Blocks/IO/@Mnemonic[contains(.,'_A_H')]">
    <Item>
	  <xsl:attribute name="id">
		<xsl:value-of select="devio:transformMnemoWithSuffix(../@Mnemonic,'_A_H','_H')" />
	  </xsl:attribute>
	  <Property id="Source">3</Property>
	  <Property id="Type">
		<xsl:choose>
		  <xsl:when test="../@Type = '8'">1</xsl:when>
		  <xsl:when test="../@Type = '20'">3</xsl:when>
		  <xsl:otherwise>2</xsl:otherwise>
		</xsl:choose>
	  </Property>
	  <Property id="Description">
		<xsl:value-of select="../@Description"/>
	  </Property>
	  <xsl:choose>
		<xsl:when test="../@Type = '8'">
		   <Property id="Log0_1">1</Property>
		   <Property id="Log1_0">1</Property>	  
		   <Property id="AlarmActiveAt1">1</Property>	  
		</xsl:when>
	  </xsl:choose>
	  <Property id="OPC_Server">DEVIO_OPC</Property>
	  <Property id="OPC_Group">GR1S</Property>
	  <Property id="OPC_ItemId">
		<xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,concat('.',../@Mnemonic))"/>
	  </Property>
	  <Property id="Alarm">1</Property>	
    </Item>
  </xsl:template>

  <xsl:template match="/DevioDbUpdate/Device/AllBlocks/Blocks/IO/@Mnemonic[contains(.,'_ALM')]">
    <Item>
      <xsl:attribute name="id">
        <xsl:value-of select="devio:transformMnemoWithSuffix(../@Mnemonic,'_ALM','')" />
      </xsl:attribute>
      <Property id="Source">3</Property>
      <Property id="Type">
        <xsl:choose>
          <xsl:when test="../@Type = '8'">1</xsl:when>
          <xsl:when test="../@Type = '20'">3</xsl:when>
          <xsl:otherwise>2</xsl:otherwise>
        </xsl:choose>
      </Property>
      <Property id="Description">
        <xsl:value-of select="../@Description"/>
      </Property>
      <xsl:choose>
        <xsl:when test="../@Type = '8'">
      	   <Property id="Log0_1">1</Property>
      	   <Property id="Log1_0">1</Property>	  
      	   <Property id="AlarmActiveAt1">1</Property>	  
	</xsl:when>
      </xsl:choose>
      <Property id="OPC_Server">DEVIO_OPC</Property>
      <Property id="OPC_Group">GR1S</Property>
      <Property id="OPC_ItemId">
        <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,concat('.',../@Mnemonic))"/>
      </Property>
      <Property id="Alarm">1</Property>
    </Item>
  </xsl:template>

  <xsl:template match="/DevioDbUpdate/Device/AllBlocks/Blocks/IO/@Mnemonic[starts-with(.,'ALARM_')]">
    <Item>
      <xsl:attribute name="id">
        <xsl:value-of select="devio:transformMnemoWithPrefix(../@Mnemonic,'ALARM_','')" />
      </xsl:attribute>
      <Property id="Source">3</Property>
      <Property id="Type">
        <xsl:choose>
          <xsl:when test="../@Type = '8'">1</xsl:when>
          <xsl:when test="../@Type = '20'">3</xsl:when>
          <xsl:otherwise>2</xsl:otherwise>
        </xsl:choose>
      </Property>
      <Property id="Description">
        <xsl:value-of select="../@Description"/>
      </Property>
      <xsl:choose>
        <xsl:when test="../@Type = '8'">
      	   <Property id="Log0_1">1</Property>
      	   <Property id="Log1_0">1</Property>	  
      	   <Property id="AlarmActiveAt1">1</Property>	  
	</xsl:when>
      </xsl:choose>
      <Property id="OPC_Server">DEVIO_OPC</Property>
      <Property id="OPC_Group">GR1S</Property>
      <Property id="OPC_ItemId">
        <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,concat('.',../@Mnemonic))"/>
      </Property>
      <Property id="Alarm">1</Property>
    </Item>
  </xsl:template>

  <xsl:template match="/DevioDbUpdate/Device/AllBlocks/Blocks/IO/@Mnemonic[starts-with(.,'A_')]">
    <Item>
      <xsl:attribute name="id">
        <xsl:value-of select="devio:transformMnemoWithPrefix(../@Mnemonic,'A_','')" />
      </xsl:attribute>
      <Property id="Source">3</Property>
      <Property id="Type">
        <xsl:choose>
          <xsl:when test="../@Type = '8'">1</xsl:when>
          <xsl:when test="../@Type = '20'">3</xsl:when>
          <xsl:otherwise>2</xsl:otherwise>
        </xsl:choose>
      </Property>
      <Property id="Description">
        <xsl:value-of select="../@Description"/>
      </Property>
      <xsl:choose>
        <xsl:when test="../@Type = '8'">
      	   <Property id="Log0_1">1</Property>
      	   <Property id="Log1_0">1</Property>	  
      	   <Property id="AlarmActiveAt1">1</Property>	  
	</xsl:when>
      </xsl:choose>
      <Property id="OPC_Server">DEVIO_OPC</Property>
      <Property id="OPC_Group">GR1S</Property>
      <Property id="OPC_ItemId">
        <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,concat('.',../@Mnemonic))"/>
      </Property>
      <Property id="Alarm">1</Property>
    </Item>
  </xsl:template>

  <xsl:template match="/DevioDbUpdate/Device/AllBlocks/Blocks/IO/@Mnemonic[starts-with(.,'HA_')]">
    <Item>
      <xsl:attribute name="id">
        <xsl:value-of select="devio:transformMnemoWithPrefix(../@Mnemonic,'HA_','H_')" />
      </xsl:attribute>
      <Property id="Source">3</Property>
      <Property id="Type">
        <xsl:choose>
          <xsl:when test="../@Type = '8'">1</xsl:when>
          <xsl:when test="../@Type = '20'">3</xsl:when>
          <xsl:otherwise>2</xsl:otherwise>
        </xsl:choose>
      </Property>
      <Property id="Description">
        <xsl:value-of select="../@Description"/>
      </Property>
      <xsl:choose>
        <xsl:when test="../@Type = '8'">
      	   <Property id="Log0_1">1</Property>
      	   <Property id="Log1_0">1</Property>	  
      	   <Property id="AlarmActiveAt1">1</Property>	  
	</xsl:when>
      </xsl:choose>
      <Property id="OPC_Server">DEVIO_OPC</Property>
      <Property id="OPC_Group">GR1S</Property>
      <Property id="OPC_ItemId">
        <xsl:value-of select="concat(/DevioDbUpdate/Device/@Mnemonic,concat('.',../@Mnemonic))"/>
      </Property>
      <Property id="Alarm">1</Property>
    </Item>
  </xsl:template>
<!--
  <xsl:template match="/DevioDbUpdate/Device/AllHistoricals/Historical/HistoricLink/@Mnemonic[not(contains(.,'_A_H')) and not(contains(.,'_ALM')) and not(contains(.,'ALARM_')) and not(contains(.,'A_')) and not(contains(.,'HA_'))]">
    <Item>
      <xsl:attribute name="id">
        <xsl:choose>
          <xsl:when test="string-length(../@Mnemonic) > 20">
            <xsl:choose>
              <xsl:when test="contains(../@Mnemonic,':')">
                <xsl:value-of select="concat(substring-before(../@Mnemonic,':'),concat('.',substring-after(substring-after(../@Mnemonic,':'),':')))"/>
              </xsl:when>
              <xsl:otherwise>
                <xsl:value-of select="../@Mnemonic"/>
              </xsl:otherwise>
            </xsl:choose>
          </xsl:when>
          <xsl:otherwise>
            <xsl:value-of select="../@Mnemonic"/>
          </xsl:otherwise>
        </xsl:choose>
      </xsl:attribute>
      <Property id="Description"></Property>		
      <Property id="Primary">1</Property>
    </Item>
  </xsl:template>
 -->
</xsl:stylesheet>
