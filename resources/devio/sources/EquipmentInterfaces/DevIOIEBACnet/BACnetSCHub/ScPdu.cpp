
//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetSCHub/ScPdu.h"
#include <string>

namespace DevIO { namespace BACnetSCHub {

//-----------------------------------------------------------------------------
// class ScPdu

ScPdu::ScPdu(ScPduIterator scPduIt)
{
    bvlcFunction = *scPduIt;
    ScPduIterator pduIt = ++scPduIt;

    std::vector<unsigned char> payload;
    payload.insert(payload.begin(), pduIt.first, pduIt.last);

    int offset = decodeHeader(messageId, originatingVirtualAddress, destinationVirtualAddress, headerOptionType, mustUnderstand, payload);
    if (offset < payload.size())
        m_pduIt = pduIt.advance(offset);
}

ScPdu::~ScPdu()
{

}

std::vector<unsigned char> ScPdu::pdu()
{
    std::vector<unsigned char> payload;
    payload.insert(payload.begin(), m_pduIt.first, m_pduIt.last);
    return payload;
}

std::string ScPdu::sPdu()
{
    return std::string(m_pduIt.first, m_pduIt.last);
}

int ScPdu::decodeHeader(unsigned short& messageId, std::string& originatingVirtualAddress,
    std::string& destinationVirtualAddress,
    unsigned short& headerOptionType,
    unsigned short& mustUnderstand,
    std::vector<unsigned char> pdu)
{
    // Control Flags(1-octet) - Determines presence of optional fields ( indicates which optional parts are present)
    // Bit 7..4 Reserved Shall be zero.
    int offset = 1;
    // Message ID(2-octet) - The message identifier
    messageId = (unsigned short)(pdu[offset] * 0x100U + pdu[offset + 1]);
    offset += 2;

    // Bit 2 - Destination Virtual Address Flag
    if (pdu[0] & 0x04)
    {
        // 0 or 6-octets - Optional field, destination VMAC address
        std::string vmac(pdu.begin() + offset, pdu.begin() + offset + 6);
        destinationVirtualAddress = vmac;
        offset += 6;
    }

    // Bit 3 - Originating Virtual Address Flag
    if (pdu[0] & 0x08)
    {
        // 0 or 6-octets - Optional field, originating node VMAC address
        std::string vmac(pdu.begin() + offset, pdu.begin() + offset + 6);
        originatingVirtualAddress = vmac;
        offset += 6;
    }

    // Bit 0 - Data Options
    // Optional field, header options accompanying a payload containing data for upper layers
    if (pdu[0] & 0x01)
    {
        while (offset < pdu.size())
        {
            // Header Marker 1-octet Flags for the header option and numeric header option type.
            unsigned char hm = pdu[offset];
            // Bit 5 - Header Data Flag
            if (hm & 0x20 && ((offset + 2) < pdu.size()))
            {
                // Header Length
                // Optional length of the 'Header Data' field, in octets. Present if and only,
                // if the 'Header Data Flag' flag is set(1).
                uint16_t size = (pdu[offset + 1] << 8) | pdu[offset + 2];
                offset += size;
                // 1-octet - Header Marker
                // 0 or 2-octets - Header Length
                offset += 3;
            }
            else
                offset += 1;

            // Bits 4..0: Header Option Type 1..31, The numeric header option type (Secure Path or Proprietary Header Option)
            headerOptionType = (unsigned short)(hm & 0x1F);

            // Bit 6: Must Understand
            mustUnderstand = (unsigned short)(hm & 0x10);

            // Bit 7 - More Options
            // Another header option follows in the list
            if (!(hm & 0x80))
                break;
        }
    }

    return offset;
}

std::string ScPdu::decodeResult(std::vector<unsigned char> payload, bool& ack)
{
    // BVLC function for which this is a result
    unsigned char function = payload[0];
    std::string res = "Result For BVLC Function ";
    res += std::to_string(function);
    // Result Code
    unsigned char result = payload[1];
    if (result == 1 && payload.size() >= 6)  // X'01' - NAK: The BVLC function failed
    {
        // Error Class
        unsigned short errorClass = payload[3] << 8 | payload[4];
        res += "\n Error Class ";
        res += std::to_string(errorClass);
        // Error Code
        unsigned short errorCode = payload[5] << 8 | payload[6];
        res += "\n Error Code ";
        res += std::to_string(errorCode);
        // Error Details - Can be empty. 
        if (payload.size() >= 7)
        {
            std::string message(payload.begin() + 7, payload.end());
            res += "\n ";
            res += message;
        }
    }
    else
        ack = true;

    return res;
}
}}