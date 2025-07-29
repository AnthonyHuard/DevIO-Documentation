using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Windows.Forms;
using System.Net;

using System.Runtime.Serialization.Json;
using System.IO;
using System.Runtime.InteropServices;
using System.Text.RegularExpressions;
using System.Threading.Tasks;
using System.Threading;


namespace SimulGenericDevice
{
    
    public partial class Form1 : Form
    {
        private string _Url;
        private uint _idReceiver;
        private bool _listenerStarted;
        private HttpListener _listener;
        private ListBoxWriter _writer;

        public Form1()
        {
            InitializeComponent();
            this.HttpMethodBox.Text = "GET";
            _writer = new ListBoxWriter(DebugWin); 
            Console.SetOut(_writer);
        }
        public class ListBoxWriter : TextWriter 
        {
            private readonly ListBox _list;
            private StringBuilder _content = new StringBuilder();

            public ListBoxWriter(ListBox list)
            {
                _list = list;
            }

            public override Encoding Encoding
            {
                get { return Encoding.UTF8; }
            }
            public override void Write(char value)
            {
                base.Write(value);
                _content.Append(value);

                if (value != '\n') return;
                if (_list.InvokeRequired)
                {
                    try
                    {
                        _list.Invoke(new MethodInvoker(() => _list.Items.Add(_content.ToString())));
                        _list.Invoke(new MethodInvoker(() => _list.SelectedIndex = _list.Items.Count - 1));
                        _list.Invoke(new MethodInvoker(() => _list.SelectedIndex = -1));
                    }
                    catch (ObjectDisposedException ex)
                    {
                        Console.WriteLine( ex.Message );
                    }
                }
                else
                {
                    _list.Items.Add(_content.ToString());
                    _list.SelectedIndex = _list.Items.Count - 1;
                    _list.SelectedIndex = -1;
                }
                _content = new StringBuilder();
            }
        }
        public class serviceData
        {
            public string url { get; set; }
            public string httpMethod { get; set; }
            public string contentType { get; set; }
            public string bodytemplate { get; set; }
        }
        public class dataObject
        {
            public string deviceId { get; set; }
            public string sensorId { get; set; }
            public string value { get; set; }
            public string timestamp { get; set; }
        }
        private void Form1_Load(object sender, EventArgs e)
        {
           
        }

        private void openFileDialog1_FileOk(object sender, CancelEventArgs e)
        {

        }

        private void comboBox1_SelectedIndexChanged(object sender, EventArgs e)
        {

        }

        private void HttpMethodBox_SelectedIndexChanged(object sender, EventArgs e)
        {
            if (this.HttpMethodBox.Text == "POST")
            {
                this.bodyTemplate.Visible = true;
                this.BodyTemplateBox.Visible = true;
            }
            else
            {
                this.bodyTemplate.Visible = false;
                this.BodyTemplateBox.Visible = false;
            }
        }

        private void selectFile_Click(object sender, EventArgs e)
        {
            if (openFileDialog1.ShowDialog() == System.Windows.Forms.DialogResult.OK)
            {
                this.file.Text = this.openFileDialog1.FileName; 
            }
        }
        private Thread _serverThread;
        private List<string> ListenUrlList = new List<string>();
        private void Listen()
        {
            /*AllocConsole();
            Console.Title = "Listner device";*/
            try
            {
                _Url = this.URLBox.Text;
                _listener = new HttpListener();
                string ListenUrl;
                string pattern = @"\:(\d+)";
                Match match = Regex.Match(_Url, pattern);
                if (_Url.IndexOf("http://", StringComparison.OrdinalIgnoreCase) >= 0)
                {
                    if (match.Success)
                        ListenUrl = "http://+:" + match.Groups[1].Value + "/";
                    else
                        ListenUrl = "http://+:80/";
                }
                else if (_Url.IndexOf("https://", StringComparison.OrdinalIgnoreCase) >= 0)
                {
                    if (match.Success)
                        ListenUrl = "https://+:" + match.Groups[1].Value + "/";
                    else
                        ListenUrl = "https://+:443/";
                }
                else
                    ListenUrl = "http://+:80/";

                ListenUrlList.Add(ListenUrl);
                _listener.Prefixes.Add(ListenUrl);
                Console.WriteLine("Listener add this URL: {0}", ListenUrl);
                _idReceiver = 0;
                _listener.Start();
                _listenerStarted = true;
                IAsyncResult result;
                while (_listener.IsListening)
                {
                    result = _listener.BeginGetContext(new AsyncCallback(ListenerCallback), _listener);
                    result.AsyncWaitHandle.WaitOne();
                }
            }
            catch (Exception ex)
            {
                Console.WriteLine("Bad ListenUrl: {0}", ex.Message);
            }
        }
        private void SendService_Click(object sender, EventArgs e)
        {
            if (!_listenerStarted)
            {
                _serverThread = new Thread(this.Listen);
                _serverThread.Start();
            }
            else
            {
                _Url = this.URLBox.Text;
                string ListenUrl;
                string pattern = @"\:(\d+)";
                Match match = Regex.Match(_Url, pattern);
                if (_Url.IndexOf("http://", StringComparison.OrdinalIgnoreCase) >= 0)
                {
                    if (match.Success)
                        ListenUrl = "http://+:" + match.Groups[1].Value + "/";
                    else
                        ListenUrl = "http://+:80/";
                }
                else if (_Url.IndexOf("https://", StringComparison.OrdinalIgnoreCase) >= 0)
                {
                    if (match.Success)
                        ListenUrl = "https://+:" + match.Groups[1].Value + "/";
                    else
                        ListenUrl = "https://+:443/";
                }
                else
                    ListenUrl = "http://+:80/";

                if (!ListenUrlList.Contains(ListenUrl))
                {
                    ListenUrlList.Add(ListenUrl);
                    _listener.Prefixes.Add(ListenUrl);
                    Console.WriteLine("Listener add this URL: {0}", ListenUrl);
                }
            }
          
            try
            {
                string uri = this.DevIOURL.Text;
                uri += "devices/" + this.device.Text + "/callback";
                WebRequest request = WebRequest.Create(uri);
                request.Method = "POST";
                request.ContentType = "application/json";
                serviceData data = new serviceData() { url = this.URLBox.Text, httpMethod = this.HttpMethodBox.Text, contentType = this.contentTypeBox.Text, bodytemplate = this.BodyTemplateBox.Visible? this.BodyTemplateBox.Text:"" };
                DataContractJsonSerializer ser = new DataContractJsonSerializer(typeof(serviceData));
                MemoryStream stream1 = new MemoryStream();
                ser.WriteObject(stream1, data);
                byte[] byteArray = stream1.ToArray();
                request.ContentLength = byteArray.Length;
                // Get the request stream.
                Stream dataStream = request.GetRequestStream();
               
                // Write the data to the request stream.
                dataStream.Write(byteArray, 0, byteArray.Length);
                // Close the Stream object.
                dataStream.Close();

                WebResponse response = request.GetResponse();
                System.Windows.Forms.MessageBox.Show(((HttpWebResponse)response).StatusDescription);
                response.Close();
            }
            catch(Exception ex)
            {
                System.Windows.Forms.MessageBox.Show(ex.Message);
            }      

        }
        public bool IsListening()
        {
            if (_listener != null)
                return _listener.IsListening;
            else
                return false;
        }

        public void ListenerCallback(IAsyncResult result)
        {
            HttpListener listener = (HttpListener)result.AsyncState;
            // Call EndGetContext to complete the asynchronous operation.
            try
            {
                uint idReceiver = _idReceiver++;
                HttpListenerContext context = listener.EndGetContext(result);
                Process(context, idReceiver);
            }
            catch (Exception ex)
            {
            }
        }
        private void Process(HttpListenerContext context, uint idReceiver)
        {
            HttpListenerRequest request = context.Request;

            string AbsoluteUri = context.Request.Url.AbsoluteUri;
            Console.WriteLine("(Listener Ctx[{0}]) Start Process AbsoluteUri:\"{1}\"", idReceiver, AbsoluteUri);

            System.Collections.Specialized.NameValueCollection headers = request.Headers;
            // Get each header and display each value.
            foreach (string key in headers.AllKeys)
            {
                string[] values = headers.GetValues(key);
                if (values.Length > 0)
                {
                    string log = String.Format("(Listener Ctx[{0}]) Header key[{1}] = ", idReceiver, key);
                    foreach (string value in values)
                    {
                        log += value;
                        log += " ";
                    }
                    Console.WriteLine("log {0}", log);

                }
                else
                    Console.WriteLine("(Listener Ctx[{0}]) There is no value associated with the header.", idReceiver);
            }
            Console.WriteLine("(Listener Ctx[{0}]) Request HttpMethod={1} HttpVersion={2} ContentType={3}", idReceiver, request.HttpMethod, request.ProtocolVersion, request.ContentType);

            if (request.HttpMethod == "POST" &&!request.HasEntityBody)
            {
                Console.WriteLine("(Listener Ctx[{0}]) No client data was sent with the request.", idReceiver);
                context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                context.Response.Close();
            }

            if (request.Url.AbsolutePath.Contains("writecallback"))
            {
                System.IO.Stream body = request.InputStream;
                System.Text.Encoding encoding = request.ContentEncoding;
                System.IO.StreamReader reader = new System.IO.StreamReader(body, encoding);
                Console.WriteLine("(Listener Ctx[{0}]) Client data content length {1}", idReceiver, request.ContentLength64);
                // Convert the data to a string and display it on the console.
                string s = reader.ReadToEnd();
                Console.WriteLine("(Listener Ctx[{0}]) Client data {1}", idReceiver, s);
                body.Close();
                reader.Close();
                context.Response.StatusCode = (int)HttpStatusCode.OK;
                Console.WriteLine("(Listener Ctx[{0}]) Stop Process writecallback return HttpStatus:{1}", idReceiver, context.Response.StatusCode);
                context.Response.Close();
            }
            else
            {
                Console.WriteLine("(Listener Ctx[{0}]) {1} not supported", idReceiver, request.Url.AbsolutePath);
                context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                context.Response.Close();
            }
        }
        private void SendFile_Click(object sender, EventArgs e)
        {
            try
            {
                string uri = this.DevIOURL.Text;
                uri += "devices/" + this.device.Text + "/pushdata";
                WebRequest request = WebRequest.Create(uri);
                request.Method = "POST";
                request.ContentType = "application/x-www-form-urlencoded";
                FileStream filestream = new FileStream(this.file.Text, FileMode.Open);
                byte[] byteArray = new byte[filestream.Length];
                filestream.Read(byteArray, 0, byteArray.Length);
                filestream.Close();

                string encodedS = System.Convert.ToBase64String(byteArray);
                byte[] buffer64 = System.Text.Encoding.ASCII.GetBytes(encodedS);


                request.ContentLength = buffer64.Length;
                // Get the request stream.
                Stream dataStream = request.GetRequestStream();
                dataStream.Write(buffer64, 0, buffer64.Length);
                // Close the Stream object.
                dataStream.Close();
                WebResponse response = request.GetResponse();
                System.Windows.Forms.MessageBox.Show(((HttpWebResponse)response).StatusDescription);
                response.Close();
            }
            catch (Exception ex)
            {
                System.Windows.Forms.MessageBox.Show(ex.Message);
            }

        }

        private void SendData_Click(object sender, EventArgs e)
        {
            try
            {
                string uri = this.DevIOURL.Text;
                uri += "devices/pushdata";
                WebRequest request = WebRequest.Create(uri);
                request.Method = "POST";
                request.ContentType = "application/json";
                dataObject data = new dataObject() { deviceId = this.device.Text, sensorId = this.SensorIdBox.Text, value = this.ValeurBox.Text, timestamp = this.TimstampBox.Text };
                DataContractJsonSerializer ser = new DataContractJsonSerializer(typeof(dataObject));
                MemoryStream stream1 = new MemoryStream();
                ser.WriteObject(stream1, data);
                byte[] byteArray = stream1.ToArray();
                request.ContentLength = byteArray.Length;
                // Get the request stream.
                Stream dataStream = request.GetRequestStream();

                // Write the data to the request stream.
                dataStream.Write(byteArray, 0, byteArray.Length);
                // Close the Stream object.
                dataStream.Close();

                WebResponse response = request.GetResponse();
                System.Windows.Forms.MessageBox.Show(((HttpWebResponse)response).StatusDescription);
                response.Close();  
            }
            catch (Exception ex)
            {
                System.Windows.Forms.MessageBox.Show(ex.Message);
            }
        }

    }
}
