using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using Microsoft.Azure.Devices.Client;
using Microsoft.Azure.Devices.Common;

namespace ArchivesIoTHub
{
    static public class DevioArchivesIoTHubCS
    {
        static string Iothub_Host_Name;
        static string Device_Id;
        static string SharedAccessKeyName;
        static string SharedAccessKey;
        static bool RegisterDevices = false;
        static TransportType Transport_Type;
        static Microsoft.Azure.Devices.RegistryManager registryManager;

        static Dictionary<string, DeviceClient> DeviceClientMap = new Dictionary<string, DeviceClient>();

        private const string TRANSPORT_TYPE_AMQP = "Amqp";
        private const string TRANSPORT_TYPE_AMQP_WS = "Amqp_ws";
        private const string TRANSPORT_TYPE_AMQP_TCP = "Amqp_tcp";
        private const string TRANSPORT_TYPE_MQTT = "Mqtt";
        private const string TRANSPORT_TYPE_MQTT_WS = "Mqtt_ws";
        private const string TRANSPORT_TYPE_MQTT_TCP = "Mqtt_tcp";
        private const string TRANSPORT_TYPE_HTTP = "Http1";

        static public string Init(string hostName, string deviceId, string deviceKey, string transportType)
        {

            Iothub_Host_Name = hostName;
            Device_Id = deviceId;
            SharedAccessKey = deviceKey;

            if (transportType == TRANSPORT_TYPE_AMQP)
                Transport_Type = TransportType.Amqp;
            else if (transportType == TRANSPORT_TYPE_AMQP_WS)
                Transport_Type = TransportType.Amqp_WebSocket_Only;
            else if (transportType == TRANSPORT_TYPE_AMQP_TCP)
                Transport_Type = TransportType.Amqp_Tcp_Only;
            else if (transportType == TRANSPORT_TYPE_HTTP)
                Transport_Type = TransportType.Http1;
            else if (transportType == TRANSPORT_TYPE_MQTT)
                Transport_Type = TransportType.Mqtt;
            else if (transportType == TRANSPORT_TYPE_MQTT_WS)
                Transport_Type = TransportType.Mqtt_WebSocket_Only;
            else if (transportType == TRANSPORT_TYPE_MQTT_TCP)
                Transport_Type = TransportType.Mqtt_Tcp_Only;
            else
            {
                Transport_Type = TransportType.Http1;
                return TRANSPORT_TYPE_HTTP;
            }

            return "";
        }

        static public string Init(string hostName, string sharedAccessKey, string transportType, bool registerDevices)
        {

            Iothub_Host_Name = hostName;
            SharedAccessKeyName = "iothubowner";
            SharedAccessKey = sharedAccessKey;
            RegisterDevices = registerDevices;

            if (transportType == TRANSPORT_TYPE_AMQP)
                Transport_Type = TransportType.Amqp;
            else if (transportType == TRANSPORT_TYPE_AMQP_WS)
                Transport_Type = TransportType.Amqp_WebSocket_Only;
            else if (transportType == TRANSPORT_TYPE_AMQP_TCP)
                Transport_Type = TransportType.Amqp_Tcp_Only;
            else if (transportType == TRANSPORT_TYPE_HTTP)
                Transport_Type = TransportType.Http1;
            else if (transportType == TRANSPORT_TYPE_MQTT)
                Transport_Type = TransportType.Mqtt;
            else if (transportType == TRANSPORT_TYPE_MQTT_WS)
                Transport_Type = TransportType.Mqtt_WebSocket_Only;
            else if (transportType == TRANSPORT_TYPE_MQTT_TCP)
                Transport_Type = TransportType.Mqtt_Tcp_Only;
            else
            {
                Transport_Type = TransportType.Http1;
                return TRANSPORT_TYPE_HTTP;
            }

            return "";
        }

        static public string Create()
        {
            string error = "";
            if (Device_Id != null && SharedAccessKey != null)
            {
                string connectionString = $"HostName={Iothub_Host_Name};DeviceId={Device_Id};SharedAccessKey={SharedAccessKey}";

                try
                {
                    DeviceClient deviceClient = DeviceClient.CreateFromConnectionString(connectionString, Transport_Type);

                    if (deviceClient == null)
                        error = $"Failed to create DeviceClient! {connectionString}";
                    else
                        DeviceClientMap.Add(Device_Id, deviceClient);
                }
                catch (Exception ex)
                {
                    error = ex.Message;
                }
            }

            return error;
        }

        static public bool Archive(string timestamp, string table, string id, string equipment, string blocname, string name, string value, string status, string type, string record, bool verbose, out string message)
        {
            string error = "";
            message = "";

            DeviceClient deviceClient = null;
            string deviceName = Device_Id;
            if (deviceName == null)
                deviceName = equipment;
            bool present;
            if ((!(present = DeviceClientMap.TryGetValue(deviceName, out deviceClient)) || deviceClient == null) && SharedAccessKeyName != null)
            {
                string connectionString = $"HostName={Iothub_Host_Name};SharedAccessKeyName={SharedAccessKeyName};SharedAccessKey={SharedAccessKey}";
                try
                {
                    if (registryManager == null)
                        registryManager = Microsoft.Azure.Devices.RegistryManager.CreateFromConnectionString(connectionString);
                }
                catch (AggregateException ex)
                {
                    error = $"Exception on retrieving the registry manager {connectionString}";
                    foreach (var e in ex.InnerExceptions)
                    {
                        error += $"\n\t{e.Message}";
                        if (e.InnerException != null)
                            error += $"\n\t\t{e.InnerException.Message}";
                    }
                    if (!present) DeviceClientMap.Add(deviceName, null);
                }
                catch (Exception ex)
                {
                    if (!present) DeviceClientMap.Add(deviceName, null);
                    error = $"Exception on retrieving the registry manager {connectionString}\n\t{ex.Message}";
                }

                Microsoft.Azure.Devices.Device device = null;
                try
                {
                    if (registryManager != null)
                        device = registryManager.GetDeviceAsync(deviceName).Result;
                    if (device == null && registryManager != null && RegisterDevices)
                    {
                        device = new Microsoft.Azure.Devices.Device(deviceName);
                        device.Authentication = new Microsoft.Azure.Devices.AuthenticationMechanism();
                        device.Authentication.SymmetricKey.PrimaryKey = CryptoKeyGenerator.GenerateKey(32);
                        device.Authentication.SymmetricKey.SecondaryKey = CryptoKeyGenerator.GenerateKey(32);
                        registryManager.AddDeviceAsync(device).Wait();
                    }
                    else if (device == null)
                    {
                        if (!present) DeviceClientMap.Add(deviceName, null);
                        error = $"Device {deviceName} not registered";
                    }
                }
                catch (AggregateException ex)
                {
                    error = $"Exception on registring device {deviceName}";
                    foreach (var e in ex.InnerExceptions)
                    {
                        error += $"\n\t{e.Message}";
                        if (e.InnerException != null)
                            error += $"\n\t\t{e.InnerException.Message}";
                    }
                    if (!present) DeviceClientMap.Add(deviceName, null);
                }
                catch (Exception ex)
                {
                    if (!present) DeviceClientMap.Add(deviceName, null);
                    error = $"Exception on registring device {deviceName}\n\t{ex.Message}";
                }

                if (device != null)
                {
                    try
                    {
                        deviceClient = DeviceClient.CreateFromConnectionString(connectionString, deviceName, Transport_Type);
                        if (deviceClient == null)
                            error = $"Failed to create DeviceClient! {connectionString}";
                        else if (!present)
                            DeviceClientMap.Add(deviceName, deviceClient);
                        else
                            DeviceClientMap[deviceName] = deviceClient;
                    }
                    catch (Exception ex)
                    {
                        if (!present) DeviceClientMap.Add(deviceName, null);
                        error = ex.Message;
                    }
                }
            }
            if (deviceClient != null)
            {
                string buffer = $"{{\"Timestamp\":\"{timestamp}\", \"Table\":\"{table}\", \"Type\":\"{type}\", \"Equipment\":\"{equipment}\", \"BlocName\":\"{blocname}\", \"Name\":\"{name}\", \"Id\":{id}, \"Value\":{value}, \"Status\":\"{status}\", \"RecordType\":{record}}}";

                try
                {
                    SendEvent(deviceClient, buffer).Wait();
                    if (verbose)
                        message = "Sent: " + buffer;
                }
                catch (AggregateException ex)
                {
                    error = $"Exception on sending {buffer}";
                    foreach (var e in ex.InnerExceptions)
                        error += $"\n\t{e.Message}";
                }
                catch (Exception ex)
                {
                    error = $"Exception on sending {buffer}\n\t{ex.Message}";
                }
            }
            else if (present)
                error = ""; // Already signaled

            if (!string.IsNullOrEmpty(error))
            {
                message = error;
                return false;
            }

            return true;
        }

        static async Task SendEvent(DeviceClient deviceClient, string buffer)
        {
            Message eventMessage = new Message(Encoding.UTF8.GetBytes(buffer));
            eventMessage.ContentType = "application/json";
            eventMessage.ContentEncoding = "utf-8";
            await deviceClient.SendEventAsync(eventMessage);
        }
    }
}
