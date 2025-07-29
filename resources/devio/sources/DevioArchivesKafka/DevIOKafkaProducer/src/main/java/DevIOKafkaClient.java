
import java.io.IOException;
import java.util.Properties;
import org.apache.kafka.clients.producer.KafkaProducer;
import org.apache.kafka.clients.producer.Producer;
import org.apache.kafka.clients.producer.ProducerRecord;
import org.apache.log4j.FileAppender;
import org.apache.log4j.PatternLayout;
import org.apache.log4j.Level;
import org.apache.log4j.Logger;

/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
/**
 *
 * @author Frederic
 */
public class DevIOKafkaClient {

    public Producer<String, byte[]> producer;
    Properties props = new Properties();
	static int counter = 0;

	private static Logger LOGGER;

    public DevIOKafkaClient(String filename, String lvl) throws IOException {
	
		if (counter == 0)
		{
			FileAppender fAppender = new FileAppender(new PatternLayout("%d{yyyy-MM-dd HH:mm:ss.SSS} %-5p %c{1}:%L - %m%n"), filename, true);
			Level level = Level.FATAL;
			if (lvl.equals("OFF")) level = Level.OFF;
			else if (lvl.equals("FATAL")) level = Level.FATAL;
			else if (lvl.equals("ERROR")) level = Level.ERROR;
			else if (lvl.equals("WARN")) level = Level.WARN;
			else if (lvl.equals("INFO")) level = Level.INFO;
			else if (lvl.equals("DEBUG")) level = Level.DEBUG;
			else if (lvl.equals("TRACE")) level = Level.TRACE;
			else if (lvl.equals("ALL")) level = Level.ALL;
			fAppender.setThreshold(level);
			org.apache.log4j.BasicConfigurator.configure(fAppender);
			LOGGER  = Logger.getLogger(DevIOKafkaClient.class);
		}

		counter += 1;
		LOGGER.debug("DevIOKafkaClient::DevIOKafkaClient " + Integer.toString(counter));
    }

    public int init(String brokers, String[] propArray) {
		boolean hasAcks = false;
		boolean hasBatchSize = false;
		boolean hasLingerMs = false;
		boolean hasBufferMemory = false;
		boolean hasKeySerializer = false;
		boolean hasValueSerializer = false;

        props.put("bootstrap.servers", brokers);
        for (int i = 0; i < propArray.length; i++) {
            String str = propArray[i];
            int p = str.indexOf('=');
            if (p < 0) {
                continue;
            }

            String key = str.substring(0, p);
            String val = str.substring(p + 1);
            props.put(key, val);

			if (key.equals("batch.size")) { hasBatchSize = true; }
			else if (key.equals("linger.ms")) { hasLingerMs = true; }
			else if (key.equals("buffer.memory")) { hasBufferMemory = true; }
			else if (key.equals("key.serializer")) { hasKeySerializer = true; }
			else if (key.equals("value.serializer")) { hasValueSerializer = true; }
			else if (key.equals("acks")) { hasAcks = true; }
        }

		if (!hasAcks) props.put("acks", "all");
		if (!hasBatchSize) props.put("batch.size", 16384);
		if (!hasLingerMs) props.put("linger.ms", 1);
		if (!hasBufferMemory) props.put("buffer.memory", 33554432);
		if (!hasKeySerializer) props.put("key.serializer", "org.apache.kafka.common.serialization.StringSerializer");
		if (!hasValueSerializer) props.put("value.serializer", "org.apache.kafka.common.serialization.ByteArraySerializer");

		try {
			producer = new KafkaProducer<>(props);
		}
		catch (Exception e)
		{
			return 1;
		}
        return 0;
    }

    public int send(String topic, byte[] msg) throws Exception {
        producer.send(new ProducerRecord<>(topic, msg));
        return 0;
    }

    public int send(String topic, String key, byte[] msg) throws Exception {
        producer.send(new ProducerRecord<>(topic, key, msg));
        return 0;
    }
    
    public void close() {
        producer.close();
    }
}
