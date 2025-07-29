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

namespace RestHttpServer
{
    public class Log : EventArgs
    {
        public string info { get; set; }

    }
    public delegate void LogEventHandler(object sender, Log e);
    public class RestDataArgs : EventArgs
    {
        public uint currentReceive { get; set; }
        public string data { get; set; }
        public int httpStatus { get; set; }
        public string deviceId { get; set; }
        public string contentType { get; set; }
        public string secret { get; set; }
        public uint ip { get; set; }
    }

    public delegate bool ReceiveServiceCallbackEventHandler(object sender, RestDataArgs e);
    public delegate bool ReceiveFileEventHandler(object sender, RestDataArgs e);

    public class SimpleHTTPServer
    {
        public event LogEventHandler Logged;
        public event ReceiveServiceCallbackEventHandler ServiceCallbackReceived;
        public event ReceiveFileEventHandler FileReceived;

        // Invoke the Changed event; called whenever list changes

        protected virtual bool OnServiceCallbackReceived(RestDataArgs e)
        {
            if (ServiceCallbackReceived != null)
                return( ServiceCallbackReceived(this, e));
            return false;
        }
        protected virtual bool OnFileReceived(RestDataArgs e)
        {
            if (FileReceived != null)
                return FileReceived(this, e);
            return false;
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
        private string _Url;
        private string _Mode;
        private bool _NoIp;
        private Thread _serverThread;
        private uint _idReceiver;
        private HttpListener _listener;
        private bool _listenerStarted;
        private Dictionary<uint, HttpListenerResponse> _responses;

        /// <summary>
        /// Construct server.
        /// </summary>
        public SimpleHTTPServer(string url, string mode, bool noip)
        {
            _Url = url;
            _Mode = mode;
            _NoIp = noip;
        }
        /// <summary>
        /// Star server and Listen Tread
        /// </summary> 
        public void Start()
        {
            _listenerStarted = false;
            _serverThread = new Thread(this.Listen);
            _serverThread.Start();
            _responses = new Dictionary<uint, HttpListenerResponse>();
            do
            {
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

        public void UnsollResponse(uint ctx, int httpstatus)
        {
            try
            {
                HttpListenerResponse response = _responses[ctx];
                OnLogged("(Listener Ctx[{0}]) UnsollResponse  return HttpStatus:{1}", ctx, httpstatus);
                response.StatusCode = httpstatus;
                response.Close();
                _responses.Remove(ctx);
            }
            catch (KeyNotFoundException)
            {
                OnLogged("(Listener Ctx[{0}]) UnsollResponse ctx:{0} not found maybe already closed", ctx);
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

        private bool IsIPV4Address(string ip)
        {
            var type = Uri.CheckHostName(ip);
            return type == UriHostNameType.IPv4;
        }

        private void Process(HttpListenerContext context, uint idReceiver)
        {
            HttpListenerRequest request = context.Request;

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

            Regex rdata = new Regex(".*/DevIO/api/(.*)/devices/pushdata", RegexOptions.IgnoreCase);
            Regex rpushdata = new Regex(".*/DevIO/api/(.*)/devices/(.*)/pushdata", RegexOptions.IgnoreCase);
            Regex rcallback = new Regex(".*/DevIO/api/v1/devices/(.*)/callback", RegexOptions.IgnoreCase);
            Match mdata = rdata.Match(request.Url.AbsolutePath);
            Match mpushdata = rpushdata.Match(request.Url.AbsolutePath);
            Match mcallback = rcallback.Match(request.Url.AbsolutePath);
            if (mpushdata.Success) 
            {
                System.IO.Stream body = request.InputStream;
                System.Text.Encoding encoding = request.ContentEncoding;
                System.IO.StreamReader reader = new System.IO.StreamReader(body, encoding);
                OnLogged("(Listener Ctx[{0}]) Client data callback content length {1}", idReceiver, request.ContentLength64);
                // Decode data from base 64, convert it to a string and display it on the console.
                string s = reader.ReadToEnd();
                RestDataArgs args = new RestDataArgs();
                args.data = s;
                args.currentReceive = idReceiver;
                args.deviceId = mpushdata.Groups[2].ToString();
                args.contentType = request.ContentType;

                StringComparer comparer = StringComparer.OrdinalIgnoreCase;
                if (comparer.Compare(_Mode, "ATLANTIC") == 0 || comparer.Compare(_Mode, "ATLANTICV2") == 0)
                {
                    // Get the value of X-DevIO-Secret.
                    try
                    {
                        string devioSecret = headers.Get("X-DevIO-Secret");
                        if (devioSecret.Length > 0)
                            args.secret = devioSecret;
                        else
                        {
                            OnLogged("(Listener Ctx[{0}]) There is no value associated with the x-DevIO-Secret in the header.", idReceiver);
                            context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                            context.Response.Close();
                            return;
                        }
                    }
                    catch (Exception ex)
                    {
                        OnLogged("(Listener Ctx[{0}]): {1}", idReceiver, ex.Message);
                        context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                        context.Response.Close();
                        return;
                    }

                    if (!_NoIp)
                    {
                        // Get ip adresse.
                        string hostValue = request.RemoteEndPoint.ToString();
                        OnLogged("(Listener Ctx[{0}]) The remote IP address {1}.", idReceiver, hostValue);
                        if (hostValue.Length > 0)
                        {
                            string pattern = @"(.*):\d+";
                            Match match = Regex.Match(hostValue, pattern);
                            if (!match.Success)
                            {
                                OnLogged("(Listener Ctx[{0}]) Cannot extract the remote IP address {1}.", idReceiver, hostValue);
                                context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                                context.Response.Close();
                                return;
                            }

                            hostValue = match.Groups[1].Value;
                            IPAddress ipAddress;
                            if (!IPAddress.TryParse(hostValue, out ipAddress))
                            {
                                OnLogged("(Listener Ctx[{0}]) Cannot parse the remote IP address {1}.", idReceiver, hostValue);
                                context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                                context.Response.Close();
                                return;
                            }

                            if (ipAddress.AddressFamily == AddressFamily.InterNetworkV6)
                            {
                                ipAddress = Dns.GetHostEntry(ipAddress).AddressList
                                    .First(x => x.AddressFamily == AddressFamily.InterNetwork);
                            }

                            string hostIp = ipAddress.ToString();
                            if (IsIPV4Address(hostIp))
                            {
                                Byte[] bytes = ipAddress.GetAddressBytes();
                                uint uip = (uint)((bytes[0] << 24) | (bytes[1] << 16) | (bytes[2] << 8) | bytes[3]);
                                args.ip = uip;
                            }
                            else
                            {
                                OnLogged("(Listener Ctx[{0}]) The remote address not a IPV4 address {1}.", idReceiver, hostIp);
                                context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                                context.Response.Close();
                                return;
                            }
                        }
                        else
                        {
                            OnLogged("(Listener Ctx[{0}]) There is no value associated with the remote IP address in the request.", idReceiver);
                            context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                            context.Response.Close();
                            return;
                        }
                    }
                }

                body.Close();
                reader.Close();
                if (!OnFileReceived(args))
                {
                    context.Response.StatusCode = args.httpStatus;
                    OnLogged("(Listener Ctx[{0}]) Stop Process pushdata return HttpStatus:{1}", idReceiver, context.Response.StatusCode);
                    context.Response.Close();
                }
                else
                {
                    _responses[idReceiver] = context.Response;
                } 
            }
            else if (mcallback.Success) 
            {
                System.IO.Stream body = request.InputStream;
                System.Text.Encoding encoding = request.ContentEncoding;
                System.IO.StreamReader reader = new System.IO.StreamReader(body, encoding);
                OnLogged("(Listener Ctx[{0}]) Client data callback content length {1}", idReceiver, request.ContentLength64);
                // Convert the data to a string and display it on the console.
                string s = reader.ReadToEnd();
                RestDataArgs args = new RestDataArgs();
                args.data = s;
                args.currentReceive = idReceiver;
                args.deviceId = mcallback.Groups[1].ToString();
                body.Close();
                reader.Close();
                if (!OnServiceCallbackReceived(args))
                {
                    context.Response.StatusCode = args.httpStatus;
                    OnLogged("(Listener Ctx[{0}]) Stop Process callback return HttpStatus:{1}", idReceiver, context.Response.StatusCode);
                    context.Response.Close();
                }
                else
                {
                    _responses[idReceiver] = context.Response;
                } 
            }
            else if (mdata.Success)
            {
                System.IO.Stream body = request.InputStream;
                System.Text.Encoding encoding = request.ContentEncoding;
                System.IO.StreamReader reader = new System.IO.StreamReader(body, encoding);
                OnLogged("(Listener Ctx[{0}]) Client data callback content length {1}", idReceiver, request.ContentLength64);
                // Convert the data to a string and display it on the console.
                string s = reader.ReadToEnd();
                RestDataArgs args = new RestDataArgs();
                args.data = s;
                args.currentReceive = idReceiver;
                args.deviceId = "";
                args.contentType = request.ContentType;

                StringComparer comparer = StringComparer.OrdinalIgnoreCase;
                if (comparer.Compare(_Mode, "ATLANTIC") == 0 || comparer.Compare(_Mode, "ATLANTICV2") == 0)
                {
                    // Get the value of X-DevIO-Secret.
                    try
                    {
                        string devioSecret = headers.Get("X-DevIO-Secret");
                        if (devioSecret.Length > 0)
                            args.secret = devioSecret;
                        else
                        {
                            OnLogged("(Listener Ctx[{0}]) There is no value associated with the x-DevIO-Secret in the header.", idReceiver);
                            context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                            context.Response.Close();
                            return;
                        }
                    }
                    catch (Exception ex)
                    {
                        OnLogged("(Listener Ctx[{0}]): {1}", idReceiver, ex.Message);
                        context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                        context.Response.Close();
                        return;
                    }

                    if (!_NoIp)
                    {
                        // Get ip adresse.
                        string hostValue = request.RemoteEndPoint.ToString();
                        OnLogged("(Listener Ctx[{0}]) The remote IP address {1}.", idReceiver, hostValue);
                        if (hostValue.Length > 0)
                        {
                            string pattern = @"(.*):\d+";
                            Match match = Regex.Match(hostValue, pattern);
                            if (!match.Success)
                            {
                                OnLogged("(Listener Ctx[{0}]) Cannot extract the remote IP address {1}.", idReceiver, hostValue);
                                context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                                context.Response.Close();
                                return;
                            }

                            hostValue = match.Groups[1].Value;
                            IPAddress ipAddress;
                            if (!IPAddress.TryParse(hostValue, out ipAddress))
                            {
                                OnLogged("(Listener Ctx[{0}]) Cannot parse the remote IP address {1}.", idReceiver, hostValue);
                                context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                                context.Response.Close();
                                return;
                            }

                            if (ipAddress.AddressFamily == AddressFamily.InterNetworkV6)
                            {
                                ipAddress = Dns.GetHostEntry(ipAddress).AddressList
                                    .First(x => x.AddressFamily == AddressFamily.InterNetwork);
                            }

                            string hostIp = ipAddress.ToString();
                            if (IsIPV4Address(hostIp))
                            {
                                Byte[] bytes = ipAddress.GetAddressBytes();
                                uint uip = (uint)((bytes[0] << 24) | (bytes[1] << 16) | (bytes[2] << 8) | bytes[3]);
                                args.ip = uip;
                            }
                            else
                            {
                                OnLogged("(Listener Ctx[{0}]) The remote address not a IPV4 address {1}.", idReceiver, hostIp);
                                context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                                context.Response.Close();
                                return;
                            }
                        }
                        else
                        {
                            OnLogged("(Listener Ctx[{0}]) There is no value associated with the remote IP address in the request.", idReceiver);
                            context.Response.StatusCode = (int)HttpStatusCode.BadRequest;
                            context.Response.Close();
                            return;
                        }
                    }
                }
              
                body.Close();
                reader.Close();
                if (!OnFileReceived(args))
                {
                    context.Response.StatusCode = args.httpStatus;
                    OnLogged("(Listener Ctx[{0}]) Stop Process pushdata return HttpStatus:{1}", idReceiver, context.Response.StatusCode);
                    context.Response.Close();
                }
                else
                {
                    _responses[idReceiver] = context.Response;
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
