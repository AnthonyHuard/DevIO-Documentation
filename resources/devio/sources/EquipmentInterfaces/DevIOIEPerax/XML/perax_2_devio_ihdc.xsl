<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
	xmlns:msxsl="urn:schemas-microsoft-com:xslt"
	xmlns:devio="http://www.technilog.com/devio" >

	<msxsl:script language="JScript" implements-prefix="devio">
		<![CDATA[
	function computeInputEquation( dEmin, dEmax, dPmin, dPmax, polarite) {
		var polariteVal = 1;
		if ( polarite != null )
		{
			var polariteNode = polarite.nextNode();
			if ( polariteNode != null )
				polariteVal = parseInt( polariteNode.nodeValue );
		}
		var dEminVal = parseFloat( dEmin.nextNode().nodeValue );
		var dEmaxVal = 99999;
		if ( dEmax != null )
		{
			var dEmaxNode = dEmax.nextNode();
			if ( dEmaxNode != null )
				dEmaxVal = parseFloat( dEmaxNode.nodeValue );
			else if ( polariteVal == 1 )
				dEmaxVal = 32767;
			else
				dEmaxVal = 65535;
		}
		else if ( polariteVal == 0 )
		{
			dEmaxVal = 65535;
		}
		else
		{
			dEmaxVal = 32767;
		}
		var dPminVal = parseFloat( dPmin.nextNode().nodeValue );
		var dPmaxVal = parseFloat( dPmax.nextNode().nodeValue );

		var dA = (dPmaxVal - dPminVal) / (dEmaxVal - dEminVal);
		var dB = ((dPmaxVal + dPminVal) - (dA * (dEmaxVal + dEminVal))) / 2;

		//return dA + "#" + dB;
		return "1|-1|3|0|2," + dA.toExponential(15) + "|33|0|2," + dB.toExponential(15) + "|30|150";
	}
	function computeOutputEquation( dEmin, dEmax, dPmin, dPmax, polarite) {
		var polariteVal = 1;
		if ( polarite != null )
		{
			var polariteNode = polarite.nextNode();
			if ( polariteNode != null )
				polariteVal = parseInt( polariteNode.nodeValue );
		}
		var dEminVal = parseFloat( dEmin.nextNode().nodeValue );
		var dEmaxVal = 99999;
		if ( dEmax != null )
		{
			var dEmaxNode = dEmax.nextNode();
			if ( dEmaxNode != null )
				dEmaxVal = parseFloat( dEmaxNode.nodeValue );
			else if ( polariteVal == 1 )
				dEmaxVal = 32767;
			else
				dEmaxVal = 65535;
		}
		else if ( polariteVal == 0 )
		{
			dEmaxVal = 65535;
		}
		else
		{
			dEmaxVal = 32767;
		}
		var dPminVal = parseFloat( dPmin.nextNode().nodeValue );
		var dPmaxVal = parseFloat( dPmax.nextNode().nodeValue );

		var dA = (dPmaxVal - dPminVal) / (dEmaxVal - dEminVal);
		var dB = ((dPmaxVal + dPminVal) - (dA * (dEmaxVal + dEminVal))) / 2;

		//return dA + "#" + dB;
		return "1|-1|3|0|2," + dA.toExponential(15) + "|31|0|2," + dB.toExponential(15) + "|32|150";
	}
]]>
	</msxsl:script>

	<xsl:output encoding="UTF-8" standalone="yes" indent="yes" method="xml" />

	<!-- Variables pour transformer les caractères non valides dans les mnémoniques -->
	<xsl:variable name="strFrom"> 'éèêëàâäùûüîïôöç!()[]+-*/</xsl:variable>
	<xsl:variable name="strTo"  >__eeeeaaauuuiiooc_________</xsl:variable>
	<xsl:param name="equipment">P400XI_TECHNILOG</xsl:param>
	<xsl:param name="period">1000</xsl:param>
	<xsl:param name="logbook_suffix">_AH</xsl:param>
	<xsl:param name="memo_suffix">_H</xsl:param>

	<xsl:template match="/CONF">
		<DevioDbUpdate>
			<Device>
				<Parameters/>
				<Others>
					<Equipement>
						<xsl:attribute name="Mnemonic">
							<xsl:value-of select="$equipment"/>
						</xsl:attribute>
						<xsl:attribute name="ResultatDecouverte">
							<xsl:value-of select="0"/>
						</xsl:attribute>
					</Equipement>
					<ESAnalogiques>
						<xsl:call-template name="ESAnalogiques"/>
					</ESAnalogiques>
					<ESLogiques>
						<xsl:call-template name="ESLogiques"/>
					</ESLogiques>
					<Historiques>
						<xsl:call-template name="Historiques"/>
					</Historiques>
					<ProgrammesHoraires/>
				</Others>
				<NoBlocks>
					<xsl:apply-templates select="/CONF/VOIES/VOIE" mode="NoBlock">
						<xsl:with-param name="name_suffix"/>
						<xsl:with-param name="periodicity">
							<xsl:value-of select="$period" />
						</xsl:with-param>
						<xsl:with-param name="flags">0</xsl:with-param>
					</xsl:apply-templates>
					<!-- Voies TOR, ANA, CPT, CHR, Débit -->
					<xsl:apply-templates select="/CONF/CONSIGNES/CONSIGNE">
						<xsl:with-param name="name_suffix"/>
						<xsl:with-param name="periodicity">
							<xsl:value-of select="$period" />
						</xsl:with-param>
						<xsl:with-param name="flags">0</xsl:with-param>
					</xsl:apply-templates>
					<!-- Consignes entières -->
					<xsl:apply-templates select="/CONF/CONSIGNES/CONSIGNER">
						<xsl:with-param name="name_suffix"/>
						<xsl:with-param name="periodicity">
							<xsl:value-of select="$period" />
						</xsl:with-param>
						<xsl:with-param name="flags">0</xsl:with-param>
					</xsl:apply-templates>
					<!-- Consignes réelles -->
				</NoBlocks>
				<AllBlocks>
					<Blocks  Mnemonic="LB" Description="LB" Address="LB" Parameters="" Periodicity="0" IOType="0" Event="0" OPC="1" DDE="0" SNMP="0" Archive="0" ResultatDecouverte="0">
						<xsl:apply-templates select="/CONF/VOIES/VOIE[EVT]" mode="Block">
							<xsl:with-param name="name_suffix">
								<xsl:value-of select="$logbook_suffix" />
							</xsl:with-param>
							<xsl:with-param name="periodicity">0</xsl:with-param>
							<xsl:with-param name="flags">3</xsl:with-param>
						</xsl:apply-templates>
						<!-- Voies TOR, ANA, CPT, CHR, Débit -->
					</Blocks>
					<Blocks  Mnemonic="Memo" Description="Memo" Address="MEMO" Parameters="" Periodicity="0" IOType="0" Event="0" OPC="1" DDE="0" SNMP="0" Archive="0" ResultatDecouverte="0">
						<xsl:apply-templates select="/CONF/VOIES/VOIE[MEMO]" mode="Block">
							<xsl:with-param name="name_suffix">
								<xsl:value-of select="$memo_suffix" />
							</xsl:with-param>
							<xsl:with-param name="flags">1</xsl:with-param>
						</xsl:apply-templates>
						<!-- Voies TOR, ANA, CPT, CHR, Débit -->
					</Blocks>
				</AllBlocks>
				<AllHistoricals>
					<xsl:call-template name="Histo_Journal">
						<xsl:with-param name="name_suffix">
							<xsl:value-of select="$logbook_suffix" />
						</xsl:with-param>
						<xsl:with-param name="block_address">LB</xsl:with-param>
					</xsl:call-template>
					<!-- Journal événements (log bbok) -->
					<xsl:call-template name="Histos_Memo">
						<xsl:with-param name="name_suffix">
							<xsl:value-of select="$memo_suffix" />
						</xsl:with-param>
						<xsl:with-param name="block_address">MEMO</xsl:with-param>
					</xsl:call-template>
					<!-- Journaux Mémorisations -->
				</AllHistoricals>
				<AllFiles/>
			</Device>
		</DevioDbUpdate>
	</xsl:template>

	<xsl:template match="/CONF/VOIES/VOIE" mode="NoBlock">
		<xsl:param name="name_suffix" />
		<xsl:param name="periodicity" />
		<xsl:param name="flags" />

		<xsl:call-template name="Voie_Simple">
			<xsl:with-param name="name_suffix">
				<xsl:value-of select="$name_suffix"/>
			</xsl:with-param>
			<xsl:with-param name="periodicity">
				<xsl:value-of select="$periodicity"/>
			</xsl:with-param>
			<xsl:with-param name="flags">
				<xsl:value-of select="$flags"/>
			</xsl:with-param>
		</xsl:call-template>
	</xsl:template>

	<xsl:template match="/CONF/VOIES/VOIE[EVT]" mode="Block">
		<xsl:param name="name_suffix" />
		<xsl:param name="periodicity" />
		<xsl:param name="flags" />

		<xsl:call-template name="Voie_Simple">
			<xsl:with-param name="name_suffix">
				<xsl:value-of select="$name_suffix"/>
			</xsl:with-param>
			<xsl:with-param name="periodicity">
				<xsl:value-of select="$periodicity"/>
			</xsl:with-param>
			<xsl:with-param name="flags">
				<xsl:value-of select="$flags"/>
			</xsl:with-param>
		</xsl:call-template>
	</xsl:template>

	<xsl:template match="/CONF/VOIES/VOIE[MEMO]" mode="Block">
		<xsl:param name="name_suffix" />
		<xsl:param name="periodicity" />
		<xsl:param name="flags" />
		<xsl:call-template name="Voie_Simple">
			<xsl:with-param name="name_suffix">
				<xsl:value-of select="$name_suffix"/>
			</xsl:with-param>
			<xsl:with-param name="periodicity">
				<xsl:value-of select="$periodicity"/>
			</xsl:with-param>
			<xsl:with-param name="flags">
				<xsl:value-of select="$flags"/>
			</xsl:with-param>
		</xsl:call-template>
	</xsl:template>

	<xsl:template name="Voie_Simple">
		<xsl:param name="name_suffix" />
		<xsl:param name="periodicity" />
		<xsl:param name="flags" />
		<xsl:if test="./@Type[.='ET' or .='ST' or .='EA' or .='SA' or .='DEB' or .='CPT' or .='CHR']">
			<IO>
				<xsl:call-template name="Attributs_Communs_IO_head">
					<xsl:with-param name="name_suffix">
						<xsl:value-of select="$name_suffix"/>
					</xsl:with-param>
				</xsl:call-template>
				<xsl:choose>
					<xsl:when test="./@Type[.='ET' or .='ST']">
						<!-- ETOR ou STOR -->
						<xsl:attribute name="IOType">
							<xsl:choose>
								<xsl:when test="./@Type[.='ET']">
									<!-- ETOR -->
									<xsl:value-of select="'0'"/>
									<!-- Entrée -->
								</xsl:when>
								<xsl:otherwise>
									<!-- STOR -->
									<xsl:value-of select="'2'"/>
									<!-- Entree/Sortie -->
								</xsl:otherwise>
							</xsl:choose>
						</xsl:attribute>

						<xsl:attribute name="Type">8</xsl:attribute>
						<!-- DEVIO_DATA_BOOL -->

						<xsl:attribute name="Address">
							<xsl:value-of select="concat('B',./@No)"/>
						</xsl:attribute>

					</xsl:when>

					<xsl:when test="./@Type[. ='EA'] or ./@Type[.='SA'] or ./@Type[.='DEB']">
						<!-- EANA ou SANA ou Débit-->

						<xsl:attribute name="IOType">
							<xsl:choose>
								<xsl:when test="./@Type[. ='EA'] or ./@Type[.='DEB']">
									<!-- EANA ou Débit -->
									<xsl:value-of select="'0'"/>
									<!-- Entree -->
								</xsl:when>
								<xsl:otherwise>
									<!-- SANA -->
									<xsl:value-of select="'2'"/>
									<!-- Entree/Sortie -->
								</xsl:otherwise>
							</xsl:choose>
						</xsl:attribute>

						<xsl:attribute name="Type">12</xsl:attribute>
						<!-- DEVIO_DATA_USHORT -->
						<xsl:attribute name="InputEquation">
							<xsl:value-of select="devio:computeInputEquation(./ECHELLE/@RefMin,./ECHELLE/@RefMax,./ECHELLE/@Min,./ECHELLE/@Max,./@Polarite)" />
						</xsl:attribute>
						<xsl:choose>
							<xsl:when test="./@Type[. ='EA'] or ./@Type[.='DEB']">
								<!-- EANA ou Débit -->
							</xsl:when>
							<xsl:otherwise>
								<!-- SANA -->
								<xsl:attribute name="OutputEquation">
									<xsl:value-of select="devio:computeOutputEquation(./ECHELLE/@RefMin,./ECHELLE/@RefMax,./ECHELLE/@Min,./ECHELLE/@Max,./@Polarite)" />
								</xsl:attribute>
							</xsl:otherwise>
						</xsl:choose>

						<xsl:attribute name="Address">
							<xsl:value-of select="concat('W',./@No)"/>
						</xsl:attribute>

					</xsl:when>

					<xsl:when test="./@Type[. ='CPT'] or ./@Type[.='CHR']">
						<!-- Compteur ou Chrono -->

						<xsl:attribute name="IOType">0</xsl:attribute>
						<xsl:attribute name="Type">16</xsl:attribute>
						<!-- DEVIO_DATA_ULONG -->

						<xsl:attribute name="Address">
							<xsl:value-of select="concat('D',./@No)"/>
						</xsl:attribute>
						
					</xsl:when>

					<xsl:otherwise>
					</xsl:otherwise>

				</xsl:choose>
				<xsl:call-template name="Attributs_Communs_IO_tail">
					<xsl:with-param name="periodicity">
						<xsl:value-of select="$periodicity"/>
					</xsl:with-param>
					<xsl:with-param name="flags">
						<xsl:value-of select="$flags"/>
					</xsl:with-param>
				</xsl:call-template>
			</IO>
		</xsl:if>
	</xsl:template>

	<xsl:template match="/CONF/CONSIGNES/CONSIGNE">
		<xsl:param name="name_suffix" />
		<xsl:param name="periodicity" />

		<xsl:call-template name="Voie_Consigne">
			<xsl:with-param name="name_suffix">
				<xsl:value-of select="$name_suffix"/>
			</xsl:with-param>
			<xsl:with-param name="periodicity">
				<xsl:value-of select="$periodicity"/>
			</xsl:with-param>
		</xsl:call-template>
	</xsl:template>

	<xsl:template name="Voie_Consigne">
		<xsl:param name="name_suffix" />
		<xsl:param name="periodicity" />
		<xsl:param name="flags" />
		<IO>
			<xsl:call-template name="Attributs_Communs_IO_head">
				<xsl:with-param name="name_suffix">
					<xsl:value-of select="$name_suffix"/>
				</xsl:with-param>
			</xsl:call-template>

			<xsl:attribute name="Address">
				<xsl:value-of select="concat('WSP',./@No)"/>
			</xsl:attribute>

			<xsl:attribute name="IOType">2</xsl:attribute>
			<xsl:attribute name="Type">12</xsl:attribute>
			<!-- DEVIO_DATA_USHORT -->

			<xsl:call-template name="Attributs_Communs_IO_tail">
				<xsl:with-param name="periodicity">
					<xsl:value-of select="$periodicity"/>
				</xsl:with-param>
				<xsl:with-param name="flags">
					<xsl:value-of select="$flags"/>
				</xsl:with-param>
			</xsl:call-template>
		</IO>
	</xsl:template>

	<xsl:template match="/CONF/CONSIGNES/CONSIGNER">
		<xsl:param name="name_suffix" />
		<xsl:param name="periodicity" />
		<xsl:param name="flags" />
		<IO>
			<xsl:call-template name="Attributs_Communs_IO_head">
				<xsl:with-param name="name_suffix">
					<xsl:value-of select="$name_suffix"/>
				</xsl:with-param>
			</xsl:call-template>

			<xsl:attribute name="Address">
				<xsl:value-of select="concat('RSP',./@No)"/>
			</xsl:attribute>

			<xsl:attribute name="IOType">2</xsl:attribute>
			<xsl:attribute name="Type">18</xsl:attribute>

			<xsl:call-template name="Attributs_Communs_IO_tail">
				<xsl:with-param name="periodicity">
					<xsl:value-of select="$periodicity"/>
				</xsl:with-param>
				<xsl:with-param name="flags">
					<xsl:value-of select="$flags"/>
				</xsl:with-param>		
			</xsl:call-template>
		</IO>
	</xsl:template>

	<xsl:template name="Attributs_Communs_IO_head">
		<xsl:param name="name_suffix" />

		<xsl:attribute name="Mnemonic">
			<xsl:value-of select="concat(translate(./@Lib, $strFrom, $strTo),$name_suffix)"/>
		</xsl:attribute>

		<xsl:attribute name="Description">
			<xsl:value-of select="./@Lib"/>
		</xsl:attribute>
	</xsl:template>

	<xsl:template name="Attributs_Communs_IO_tail">
		<xsl:param name="periodicity" />
		<xsl:param name="flags" />
		<xsl:attribute name="Parameters"/>
		<xsl:attribute name="Periodicity">
			<xsl:value-of select="$periodicity"/>
		</xsl:attribute>
		<xsl:attribute name="Flags">
			<xsl:value-of select="$flags"/>
		</xsl:attribute>
		<xsl:attribute name="Event">0</xsl:attribute>
		<xsl:attribute name="OPC">1</xsl:attribute>
		<xsl:attribute name="DDE">0</xsl:attribute>
		<xsl:attribute name="SNMP">0</xsl:attribute>
		<xsl:attribute name="Archive">0</xsl:attribute>
		<xsl:attribute name="Start">0</xsl:attribute>
		<xsl:attribute name="ResultatDecouverte">0</xsl:attribute>
	</xsl:template>

	<xsl:template name="Histo_Journal">
		<xsl:param name="name_suffix" />
		<xsl:param name="block_address"/>
		<Historical Mnemonic="Journal" Description="Journal des événements (Log Book)" Address="LB"
				Parameters="-ALARMS" Periodicity="0" IOType="0" Event="0" OPC="1" DDE="0" SNMP="0" Archive="0" StorageFolder="" ResultatDecouverte="0">

			<xsl:apply-templates select="/CONF/VOIES/VOIE[EVT]" mode="HistoJ">
				<xsl:with-param name="name_suffix">
					<xsl:value-of select="$name_suffix" />
				</xsl:with-param>
				<xsl:with-param name="block_address">
					<xsl:value-of select="$block_address" />
				</xsl:with-param>
			</xsl:apply-templates>
		</Historical>
	</xsl:template>

	<xsl:template match="/CONF/VOIES/VOIE[EVT]" mode="HistoJ">
		<xsl:param name="name_suffix" />
		<xsl:param name="block_address"/>
		<HistoricLink>
			<xsl:attribute name="Mnemonic">
				<xsl:value-of select="concat($equipment,':',translate(@Lib, $strFrom, $strTo),$name_suffix)"/>
			</xsl:attribute>

			<xsl:attribute name="AddressBlock">
				<xsl:value-of select="$block_address" />
			</xsl:attribute>

			<xsl:choose>
				<xsl:when test="@Type[.='ET' or .='ST']">
					<!-- ETOR ou STOR -->
					<xsl:attribute name="Address">
						<xsl:value-of select="concat('B',@No)"/>
					</xsl:attribute>
					<xsl:attribute name="Flags">
						<xsl:value-of select="3"/>
					</xsl:attribute>
				</xsl:when>
				<xsl:when test="@Type[. ='EA' or .='SA' or .='DEB']">
					<!-- EANA ou SANA ou Débit-->
					<xsl:attribute name="Address">
						<xsl:value-of select="concat('W',@No)"/>
					</xsl:attribute>
					<xsl:attribute name="Flags">
						<xsl:value-of select="3"/>
					</xsl:attribute>
				</xsl:when>
				<xsl:when test="@Type[. ='CPT' or .='CHR']">
					<!-- Compteur ou Chrono -->
					<xsl:attribute name="Address">
						<xsl:value-of select="concat('D',@No)"/>
					</xsl:attribute>
					<xsl:attribute name="Flags">
						<xsl:value-of select="3"/>
					</xsl:attribute>
				</xsl:when>
				<xsl:otherwise/>
			</xsl:choose>
			<xsl:attribute name="ResultatDecouverte">0</xsl:attribute>
		</HistoricLink>
	</xsl:template>

	<xsl:template name="Histos_Memo">
		<xsl:param name="name_suffix" />
		<xsl:param name="block_address"/>
		<xsl:apply-templates select="/CONF/VOIES/VOIE[MEMO]" mode="HistoM">
			<xsl:with-param name="name_suffix">
				<xsl:value-of select="$name_suffix" />
			</xsl:with-param>
			<xsl:with-param name="block_address">
				<xsl:value-of select="$block_address" />
			</xsl:with-param>
		</xsl:apply-templates>
	</xsl:template>

	<xsl:template match="/CONF/VOIES/VOIE[MEMO]" mode="HistoM">
		<xsl:param name="name_suffix" />
		<xsl:param name="block_address"/>
		<Historical>
			<xsl:attribute name="Mnemonic">
				<xsl:value-of select="concat('Memo_',translate(@Lib,$strFrom, $strTo))"/>
			</xsl:attribute>
			<xsl:attribute name="Description">
				<xsl:value-of select="concat('Mémorisation de : ', @Lib)"/>
			</xsl:attribute>

			<xsl:choose>
				<xsl:when test="@Type[.='ET' or .='ST']">
					<!-- ETOR ou STOR -->
					<xsl:attribute name="Address">
						<xsl:value-of select="concat('B',@No)"/>
					</xsl:attribute>
				</xsl:when>
				<xsl:when test="@Type[. ='EA' or .='SA' or .='DEB']">
					<!-- EANA ou SANA ou Débit-->
					<xsl:attribute name="Address">
						<xsl:value-of select="concat('W',@No)"/>
					</xsl:attribute>
				</xsl:when>
				<xsl:when test="@Type[. ='CPT' or .='CHR']">
					<!-- Compteur ou Chrono -->
					<xsl:attribute name="Address">
						<xsl:value-of select="concat('D',@No)"/>
					</xsl:attribute>
				</xsl:when>
				<xsl:otherwise/>
			</xsl:choose>

			<xsl:attribute name="Parameters"/>
			<xsl:attribute name="Periodicity">0</xsl:attribute>
			<xsl:attribute name="IOType">0</xsl:attribute>
			<xsl:attribute name="Event">0</xsl:attribute>
			<xsl:attribute name="OPC">1</xsl:attribute>
			<xsl:attribute name="DDE">0</xsl:attribute>
			<xsl:attribute name="SNMP">0</xsl:attribute>
			<xsl:attribute name="Archive">0</xsl:attribute>
			<xsl:attribute name="StorageFolder" />
			<xsl:attribute name="ResultatDecouverte">0</xsl:attribute>

			<HistoricLink>
				<xsl:attribute name="Mnemonic">
					<xsl:value-of select="concat($equipment,':',translate(@Lib, $strFrom, $strTo),$name_suffix)"/>
				</xsl:attribute>

				<xsl:attribute name="AddressBlock">
					<xsl:value-of select="$block_address"/>
				</xsl:attribute>

				<xsl:choose>
					<xsl:when test="@Type[.='ET' or .='ST']">
						<!-- ETOR ou STOR -->
						<xsl:attribute name="Address">
							<xsl:value-of select="concat('B',@No)"/>
						</xsl:attribute>
						<xsl:attribute name="Flags">
							<xsl:value-of select="1"/>
						</xsl:attribute>
					</xsl:when>
					<xsl:when test="@Type[. ='EA' or .='SA' or .='DEB']">
						<!-- EANA ou SANA ou Débit-->
						<xsl:attribute name="Address">
							<xsl:value-of select="concat('W',@No)"/>
						</xsl:attribute>
						<xsl:attribute name="Flags">
							<xsl:value-of select="1"/>
						</xsl:attribute>
					</xsl:when>
					<xsl:when test="@Type[. ='CPT' or .='CHR']">
						<!-- Compteur ou Chrono -->
						<xsl:attribute name="Address">
							<xsl:value-of select="concat('D',@No)"/>
						</xsl:attribute>
						<xsl:attribute name="Flags">
							<xsl:value-of select="1"/>
						</xsl:attribute>
					</xsl:when>
					<xsl:otherwise />
				</xsl:choose>

				<xsl:attribute name="ResultatDecouverte">
					<xsl:value-of select="'0'"/>
				</xsl:attribute>
			</HistoricLink>
		</Historical>
	</xsl:template>

	<xsl:template name="ESAnalogiques">
		<xsl:for-each select="/CONF/VOIES/VOIE[@Type='EA' or @Type='SA' or @Type='DEB']">
			<IO>
				<xsl:variable name="unite" select="./@Unite"/>
				<xsl:attribute name="Numero">
					<xsl:value-of select="concat('W',./@No)"/>
				</xsl:attribute>
				<xsl:attribute name="Libelle">
					<xsl:value-of select="./@Lib"/>
				</xsl:attribute>
				<xsl:attribute name="ItemOPC">
					<xsl:value-of select="$equipment"/>.<xsl:value-of select="translate(./@Lib, $strFrom, $strTo)"/>
				</xsl:attribute>
				<xsl:attribute name="ItemOPCHistorique">
					<xsl:choose>
						<xsl:when test="MEMO">
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="concat(translate(./@Lib, $strFrom, $strTo),$logbook_suffix)"/>
						</xsl:when>
						<xsl:when test="EVT">
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="concat(translate(./@Lib, $strFrom, $strTo),$memo_suffix)"/>
						</xsl:when>
						<xsl:otherwise>
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="translate(./@Lib, $strFrom, $strTo)"/>
						</xsl:otherwise>
					</xsl:choose>
				</xsl:attribute>
				<xsl:attribute name="Unites">
					<xsl:value-of select="/CONF/TEXTES/UNITE[@No=$unite]"/>
				</xsl:attribute>
				<xsl:attribute name="Format">3</xsl:attribute>
			</IO>
		</xsl:for-each>
		<xsl:for-each select="/CONF/VOIES/VOIE[@Type='CPT' or @Type='CHR']">
			<IO>
				<xsl:variable name="unite" select="./@Unite"/>
				<xsl:attribute name="Numero">
					<xsl:value-of select="concat('D',./@No)"/>
				</xsl:attribute>
				<xsl:attribute name="Libelle">
					<xsl:value-of select="./@Lib"/>
				</xsl:attribute>
				<xsl:attribute name="ItemOPC">
					<xsl:value-of select="$equipment"/>.<xsl:value-of select="translate(./@Lib, $strFrom, $strTo)"/>
				</xsl:attribute>
				<xsl:attribute name="ItemOPCHistorique">
					<xsl:choose>
						<xsl:when test="MEMO">
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="concat(translate(./@Lib, $strFrom, $strTo),$logbook_suffix)"/>
						</xsl:when>
						<xsl:when test="EVT">
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="concat(translate(./@Lib, $strFrom, $strTo),$memo_suffix)"/>
						</xsl:when>
						<xsl:otherwise>
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="translate(./@Lib, $strFrom, $strTo)"/>
						</xsl:otherwise>
					</xsl:choose>
				</xsl:attribute>
				<xsl:attribute name="Unites">
					<xsl:value-of select="/CONF/TEXTES/UNITE[@No=$unite]"/>
				</xsl:attribute>
				<xsl:attribute name="Format">1</xsl:attribute>
			</IO>
		</xsl:for-each>
		<xsl:for-each select="/CONF/CONSIGNES/CONSIGNE">
			<IO>
				<xsl:attribute name="Numero">
					<xsl:value-of select="concat('WSP',./@No)"/>
				</xsl:attribute>
				<xsl:attribute name="Libelle">
					<xsl:value-of select="./@Lib"/>
				</xsl:attribute>
				<xsl:attribute name="ItemOPC">
					<xsl:value-of select="$equipment"/>.<xsl:value-of select="translate(./@Lib, $strFrom, $strTo)"/>
				</xsl:attribute>
				<xsl:attribute name="ItemOPCHistorique">
					<xsl:choose>
						<xsl:when test="MEMO">
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="concat(translate(./@Lib, $strFrom, $strTo),$logbook_suffix)"/>
						</xsl:when>
						<xsl:when test="EVT">
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="concat(translate(./@Lib, $strFrom, $strTo),$memo_suffix)"/>
						</xsl:when>
						<xsl:otherwise>
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="translate(./@Lib, $strFrom, $strTo)"/>
						</xsl:otherwise>
					</xsl:choose>
				</xsl:attribute>
				<xsl:attribute name="Unites"/>
				<xsl:attribute name="Format">1</xsl:attribute>
			</IO>
		</xsl:for-each>
		<xsl:for-each select="/CONF/CONSIGNES/CONSIGNER">
			<IO>
				<xsl:attribute name="Numero">
					<xsl:value-of select="concat('RSP',./@No)"/>
				</xsl:attribute>
				<xsl:attribute name="Libelle">
					<xsl:value-of select="./@Lib"/>
				</xsl:attribute>
				<xsl:attribute name="ItemOPC">
					<xsl:value-of select="$equipment"/>.<xsl:value-of select="translate(./@Lib, $strFrom, $strTo)"/>
				</xsl:attribute>
				<xsl:attribute name="ItemOPCHistorique">
					<xsl:choose>
						<xsl:when test="MEMO">
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="concat(translate(./@Lib, $strFrom, $strTo),$logbook_suffix)"/>
						</xsl:when>
						<xsl:when test="EVT">
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="concat(translate(./@Lib, $strFrom, $strTo),$memo_suffix)"/>
						</xsl:when>
						<xsl:otherwise>
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="translate(./@Lib, $strFrom, $strTo)"/>
						</xsl:otherwise>
					</xsl:choose>
				</xsl:attribute>
				<xsl:attribute name="Unites"/>
				<xsl:attribute name="Format">3</xsl:attribute>
			</IO>
		</xsl:for-each>
	</xsl:template>

	<xsl:template name="ESLogiques">
		<xsl:for-each select="/CONF/VOIES/VOIE[@Type='ET' or @Type='ST']">
			<IO>
				<xsl:variable name="suffixe0" select="ETAT/@Repos"/>
				<xsl:variable name="suffixe1" select="ETAT/@Actif"/>
				<xsl:attribute name="Numero">
					<xsl:value-of select="concat('B',./@No)"/>
				</xsl:attribute>
				<xsl:attribute name="Libelle">
					<xsl:value-of select="./@Lib"/>
				</xsl:attribute>
				<xsl:attribute name="ItemOPC">
					<xsl:value-of select="$equipment"/>.<xsl:value-of select="translate(./@Lib, $strFrom, $strTo)"/>
				</xsl:attribute>
				<xsl:attribute name="ItemOPCHistorique">
					<xsl:choose>
						<xsl:when test="MEMO">
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="concat(translate(./@Lib, $strFrom, $strTo),$logbook_suffix)"/>
						</xsl:when>
						<xsl:when test="EVT">
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="concat(translate(./@Lib, $strFrom, $strTo),$memo_suffix)"/>
						</xsl:when>
						<xsl:otherwise>
							<xsl:value-of select="$equipment"/>.<xsl:value-of select="translate(./@Lib, $strFrom, $strTo)"/>
						</xsl:otherwise>
					</xsl:choose>
				</xsl:attribute>
				<xsl:attribute name="SuffixeEtat0">
					<xsl:value-of select="/CONF/TEXTES/ETAT[@No=$suffixe0]"/>
				</xsl:attribute>
				<xsl:attribute name="SuffixeEtat1">
					<xsl:value-of select="/CONF/TEXTES/ETAT[@No=$suffixe1]"/>
				</xsl:attribute>
				<xsl:attribute name="Format">2</xsl:attribute>
			</IO>
		</xsl:for-each>
	</xsl:template>

	<xsl:template name="Historiques">
		<Historical Numero="LB" ItemOPC="Journal"/>
		<xsl:for-each select="/CONF/VOIES/VOIE/MEMO">
			<Historical>
				<xsl:attribute name="Numero">
					<xsl:choose>
						<xsl:when test="../@Type[.='ET' or .='ST']">
							<!-- ETOR ou STOR -->
							<xsl:value-of select="concat('B',../@No)"/>
						</xsl:when>
						<xsl:when test="../@Type[. ='EA' or .='SA' or .='DEB']">
							<!-- EANA ou SANA ou Débit-->
							<xsl:value-of select="concat('W',../@No)"/>
						</xsl:when>
						<xsl:when test="../@Type[. ='CPT' or .='CHR']">
							<!-- Compteur ou Chrono -->
							<xsl:value-of select="concat('D',../@No)"/>
						</xsl:when>
						<xsl:otherwise/>
					</xsl:choose>
				</xsl:attribute>
				<xsl:attribute name="ItemOPC">
					<xsl:value-of select="concat('Memo_',translate(../@Lib,$strFrom, $strTo))"/>
				</xsl:attribute>
			</Historical>
		</xsl:for-each>
	</xsl:template>
</xsl:stylesheet>
