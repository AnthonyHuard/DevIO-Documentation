
#include "avro/ValidSchema.hh"
#include "avro/Compiler.hh"
#include "avro/Encoder.hh"
#include "avro/Generic.hh"
#include "avro/Specific.hh"

#include <sstream>

char *schema = "{"
" \"type\": \"record\","
" \"name\" : \"G1_record\","
" \"fields\" : ["
" {\"name\": \"timestamp\", \"type\" : \"long\"},"
" { \"name\": \"Var1\", \"type\" : \"double\" },"
" { \"name\": \"Var2\", \"type\" : \"boolean\" }"
", { \"name\": \"tab\", \"type\" : { \"type\": \"array\", \"items\": \"int\" } }"
" ]"
" }";


int main()
{
	std::istringstream iss(schema);
	avro::ValidSchema m_schema;
	avro::compileJsonSchema(iss, m_schema);

//	avro::GenericArray* array = new avro::GenericArray(m_schema.root()->leafAt(3));

	avro::GenericDatum datum(m_schema);
	avro::GenericRecord& record = datum.value<avro::GenericRecord>();
	boost::shared_ptr<avro::OutputStream> out = avro::memoryOutputStream();
	avro::EncoderPtr e;
	e = avro::jsonEncoder(m_schema);
	e->init(*out);


	avro::GenericArray& array = record.fieldAt(3).value<avro::GenericArray>();
	avro::GenericArray::Value& values = array.value();
	values.push_back(avro::GenericDatum(123));
	values.push_back(avro::GenericDatum(456));

//	record.setFieldAt(3, array);

	avro::encode(*e, datum);
	e->flush();

	std::auto_ptr<avro::InputStream> is = avro::memoryInputStream(*out);
	std::auto_ptr<avro::StreamReader> rdr(new avro::StreamReader(*is));
	std::vector<uint8_t> bytes;
	bytes.reserve((size_t)out->byteCount());
	while (rdr->hasMore())
		bytes.push_back(rdr->read());

	return 0;
}