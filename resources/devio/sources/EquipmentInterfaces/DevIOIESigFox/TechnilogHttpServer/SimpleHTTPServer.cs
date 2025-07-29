using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;
using System.Net.Sockets;
using System.Net;
using System.IO;
using System.Threading;
using System.Diagnostics;


namespace TechnilogHttpServer
{
   
    public class Log : EventArgs
    {
        public string info { get; set; }
        
    }
    public delegate void LogEventHandler(object sender, Log e);
    public class JSONDataargs : EventArgs
    {
        public uint currentReceive { get; set; } 
        public string data { get; set; }
        public int httpStatus{ get; set; }
        public string model { get; set; }
    }
    public delegate void ReceiveUpLinkEventHandler(object sender, JSONDataargs e);
    public delegate void ReceiveBiDirEventHandler(object sender, JSONDataargs e);
    public delegate void ReceiveAckEventHandler(object sender, JSONDataargs e);

    public class SimpleHTTPServer
    {
        public event LogEventHandler Logged;
        public event ReceiveUpLinkEventHandler UpLinkReceived;
        public event ReceiveBiDirEventHandler BiDirReceived;
        public event ReceiveAckEventHandler AckReceived;
        // Invoke the Changed event; called whenever list changes
        protected virtual void OnUpLinkReceived(JSONDataargs e)
        {
            if (UpLinkReceived != null)
                UpLinkReceived(this, e);
        }
        protected virtual bool OnBiDirReceived(JSONDataargs e)
        {
            if (BiDirReceived != null)
            {
                BiDirReceived(this, e);
                return true;
            }
            return false;
        }
        protected virtual void OnAckReceived(JSONDataargs e)
        {
            if (AckReceived != null)
                AckReceived(this, e);
        }
        protected virtual void OnLogged(string format, params object[] args)
        {
            string log = String.Format(format, args);
            if (Logged != null)
            {
                Log e = new Log();
                e.info = log;
                Logged(this, e);
            }
            else
                Console.WriteLine(log);
        }
        private readonly string[] _indexFiles = { 
        "index.html", 
        "index.htm", 
        "default.html", 
        "default.htm" 
        };
        private static IDictionary<string, string> _mimeTypeMappings = new Dictionary<string, string>(StringComparer.InvariantCultureIgnoreCase) {
            #region extension to MIME type list
            {".asf", "video/x-ms-asf"},
            {".asx", "video/x-ms-asf"},
            {".avi", "video/x-msvideo"},
            {".bin", "application/octet-stream"},
            {".cco", "application/x-cocoa"},
            {".crt", "application/x-x509-ca-cert"},
            {".css", "text/css"},
            {".deb", "application/octet-stream"},
            {".der", "application/x-x509-ca-cert"},
            {".dll", "application/octet-stream"},
            {".dmg", "application/octet-stream"},
            {".ear", "application/java-archive"},
            {".eot", "application/octet-stream"},
            {".exe", "application/octet-stream"},
            {".flv", "video/x-flv"},
            {".gif", "image/gif"},
            {".hqx", "application/mac-binhex40"},
            {".htc", "text/x-component"},
            {".htm", "text/html"},
            {".html", "text/html"},
            {".ico", "image/x-icon"},
            {".img", "application/octet-stream"},
            {".iso", "application/octet-stream"},
            {".jar", "application/java-archive"},
            {".jardiff", "application/x-java-archive-diff"},
            {".jng", "image/x-jng"},
            {".jnlp", "application/x-java-jnlp-file"},
            {".jpeg", "image/jpeg"},
            {".jpg", "image/jpeg"},
            {".js", "application/x-javascript"},
            {".mml", "text/mathml"},
            {".mng", "video/x-mng"},
            {".mov", "video/quicktime"},
            {".mp3", "audio/mpeg"},
            {".mpeg", "video/mpeg"},
            {".mpg", "video/mpeg"},
            {".msi", "application/octet-stream"},
            {".msm", "application/octet-stream"},
            {".msp", "application/octet-stream"},
            {".pdb", "application/x-pilot"},
            {".pdf", "application/pdf"},
            {".pem", "application/x-x509-ca-cert"},
            {".pl", "application/x-perl"},
            {".pm", "application/x-perl"},
            {".png", "image/png"},
            {".prc", "application/x-pilot"},
            {".ra", "audio/x-realaudio"},
            {".rar", "application/x-rar-compressed"},
            {".rpm", "application/x-redhat-package-manager"},
            {".rss", "text/xml"},
            {".run", "application/x-makeself"},
            {".sea", "application/x-sea"},
            {".shtml", "text/html"},
            {".sit", "application/x-stuffit"},
            {".swf", "application/x-shockwave-flash"},
            {".tcl", "application/x-tcl"},
            {".tk", "application/x-tcl"},
            {".txt", "text/plain"},
            {".war", "application/java-archive"},
            {".wbmp", "image/vnd.wap.wbmp"},
            {".wmv", "video/x-ms-wmv"},
            {".xml", "text/xml"},
            {".xpi", "application/x-xpinstall"},
            {".zip", "application/zip"},
            #endregion
        };
        private Thread _serverThread;
        private string _Url;
        private uint _idReceiver;
        private HttpListener _listener;
        private bool _listenerStarted;
        private object _mutex;
        private Dictionary<uint, HttpListenerResponse> _responses;
        private System.Text.Encoding _encoding;

        /// <summary>
        /// Construct server with given url.
        /// </summary>
        public SimpleHTTPServer(string url)
        {
            _Url = url;
        }
        /// <summary>
        /// Star server and Listen Tread
        /// </summary> 
        public void Start()
        {
            _listenerStarted = false;
            _mutex = new object();
            _responses = new Dictionary<uint, HttpListenerResponse>();
            _serverThread = new Thread(this.Listen);
            _serverThread.Start();   
            do{
                Thread.Sleep(100);
            } while (!_listenerStarted);
            
        }
        /// <summary>
        /// Stop server and dispose all functions.
        /// </summary> 
        public void Stop()
        {
            _serverThread.Abort();
            if (_listener.IsListening)
                _listener.Stop();
        }
        /// <summary>
        /// Check server Listening
        /// </summary> 
        public bool IsListening()
        {
            if (_listener != null)
                return _listener.IsListening;
            else
                return false;
        }
        public void DownlinkResponse(uint ctx,int httpstatus,string data)
        {
            try
            {
                HttpListenerResponse response;
                lock (_mutex)
                {
                    response = _responses[ctx];
                    _responses.Remove(ctx);
                }
                OnLogged("(Listener Ctx[{0}]) DownlinkResponse  return HttpStatus:{1} data:{2}", ctx, httpstatus, data);
                response.StatusCode = httpstatus;
                if (httpstatus == (int)HttpStatusCode.OK)
                {
                    response.ContentType = "application/json";
                    response.ContentEncoding = _encoding;
                    byte[] buffer = _encoding.GetBytes(data);
                    response.ContentLength64 = buffer.Length;
                    System.IO.Stream output = response.OutputStream;
                    output.Write(buffer, 0, buffer.Length);
                    output.Close();
                }
                response.Close();
                
            }
            catch (KeyNotFoundException)
            {
                OnLogged("(Listener Ctx[{0}]) DownlinkResponse ctx:{0} not found maybe already closed", ctx);
            }
           
        }

        private void Listen()
        {
            try
            {
                _listener = new HttpListener();
                string ListenUrl = _Url;
                if (!ListenUrl.EndsWith("/"))
                    ListenUrl += "/";

                _listener.Prefixes.Add(ListenUrl);
                OnLogged("Listener add this URL: {0}", ListenUrl);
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
            catch (Exception e)
            {
                OnLogged(e.Message);
                Exception inner = e.InnerException;
                while (inner != null)
                {
                    OnLogged(inner.Message);
                    inner = inner.InnerException;
                }
                throw;
            }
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
            catch (Exception)
            {
            }
        }

        private void Process(HttpListenerContext context, uint idReceiver)
        {
            HttpListenerRequest request = context.Request;
            string Model = "";

            string AbsoluteUri = context.Request.Url.AbsoluteUri;
            OnLogged("(Listener Ctx[{0}]) Start Process AbsoluteUri:\"{1}\"", idReceiver, AbsoluteUri);

            System.Collections.Specialized.NameValueCollection headers = request.Headers;
            // Get each header and display each value.
            foreach (string key in headers.AllKeys)
            {
                string[] values = headers.GetValues(key);
                if (values.Length > 0)
                {
                    //Console.WriteLine("The values of the {0} header are:", key);
                    string log = String.Format("(Listener Ctx[{0}]) Header key[{1}] = ", idReceiver, key);
                    foreach (string value in values)
                    {
                        if (String.Compare(key, (string)"Model", 
                             StringComparison.OrdinalIgnoreCase) == 0)
                            Model += value;
                        log += value;
                        log += " ";
                    }
                    OnLogged(log);

                }
                else
                    OnLogged("(Listener Ctx[{0}]) There is no value associated with the header.", idReceiver);
            }
            OnLogged("(Listener Ctx[{0}]) Request HttpMethod={1} HttpVersion={2} ContentType={3}", idReceiver, request.HttpMethod, request.ProtocolVersion, request.ContentType);

            if (!request.HasEntityBody)
            {
                OnLogged("(Listener Ctx[{0}]) No client data was sent with the request.", idReceiver);
                context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                context.Response.Close();
            }
            else if (request.HttpMethod != "POST")
            {
                OnLogged("(Listener Ctx[{0}]) Method {1} not supported", idReceiver, request.HttpMethod);
                context.Response.StatusCode = (int)HttpStatusCode.MethodNotAllowed;
                context.Response.Close();
            }
            else if (!request.ContentType.Contains("application/json"))
            {
                OnLogged("(Listener Ctx[{0}]) ContentType {1} not supported", idReceiver, request.ContentType);
                context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                context.Response.Close();
            }
           
            if(request.Url.AbsolutePath.Contains("UPLINK"))
            {
                System.IO.Stream body = request.InputStream;
                System.Text.Encoding encoding = request.ContentEncoding;
                System.IO.StreamReader reader = new System.IO.StreamReader(body, encoding);
                OnLogged("(Listener Ctx[{0}]) Client data UPLINK content length {1}", idReceiver, request.ContentLength64);
                // Convert the data to a string and display it on the console.
                string s = reader.ReadToEnd();
                JSONDataargs args = new JSONDataargs();
				args.model = Model;
                args.data = s;
                args.httpStatus = (int)HttpStatusCode.OK;
                args.currentReceive = idReceiver;
                OnUpLinkReceived(args);
                body.Close();
                reader.Close();
                context.Response.StatusCode = args.httpStatus;
                OnLogged("(Listener Ctx[{0}]) Stop Process UPLINK return HttpStatus:{1}", idReceiver, context.Response.StatusCode);
                context.Response.Close();
            }
            else if (request.Url.AbsolutePath.Contains("ACKNOWLEDGE"))
            {
                System.IO.Stream body = request.InputStream;
                System.Text.Encoding encoding = request.ContentEncoding;
                System.IO.StreamReader reader = new System.IO.StreamReader(body, encoding);
                OnLogged("(Listener Ctx[{0}]) Client data ACKNOWLEDGE content length {1}", idReceiver, request.ContentLength64);
                // Convert the data to a string and display it on the console.
                string s = reader.ReadToEnd();
                JSONDataargs args = new JSONDataargs();
				args.model = Model;
                args.data = s;
                args.httpStatus = (int)HttpStatusCode.OK;
                args.currentReceive = idReceiver;
                OnAckReceived(args);
                body.Close();
                reader.Close();
                context.Response.StatusCode = args.httpStatus;
                OnLogged("(Listener Ctx[{0}]) Stop Process ACKNOWLEDGE return HttpStatus:{1}", idReceiver, context.Response.StatusCode);
                context.Response.Close();
            }
            else if (request.Url.AbsolutePath.Contains("BIDIR"))
            {
                System.IO.Stream body = request.InputStream;
                System.Text.Encoding encoding = request.ContentEncoding;
                _encoding = encoding;
                System.IO.StreamReader reader = new System.IO.StreamReader(body, encoding);
                OnLogged("(Listener Ctx[{0}]) Client data BIDIR content length {1}", idReceiver, request.ContentLength64);
                // Convert the data to a string and display it on the console.
                string s = reader.ReadToEnd();
                JSONDataargs args = new JSONDataargs();
				args.model = Model;
                args.data = s;
                args.httpStatus = (int)HttpStatusCode.OK;
                args.currentReceive = idReceiver;
                body.Close();
                reader.Close();
                if (!OnBiDirReceived(args))
                {
                    context.Response.StatusCode = (int)HttpStatusCode.NoContent;
                    OnLogged("(Listener Ctx[{0}]) Stop Process BIDIR return HttpStatus:{1}", idReceiver, context.Response.StatusCode);
                    context.Response.Close();
            	}
                else
                {
                    lock(_mutex)
                    {
                        _responses[idReceiver] = context.Response;
                    }
                }
            }
            else
            {
                OnLogged("(Listener Ctx[{0}]) {1} not supported", idReceiver, request.Url.AbsolutePath);
                context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                context.Response.Close();
            }
           
        }
    }
}
