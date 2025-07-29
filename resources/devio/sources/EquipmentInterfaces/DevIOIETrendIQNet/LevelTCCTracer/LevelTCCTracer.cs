using System;
using System.Collections.Generic;
using System.Text;
using System.Diagnostics;
using TCC_Support = Trend.TccSuite.TcSupportB;

namespace LevelTCCTracer
{
    public class LevelTCCTracer
    {
        public void SetInfoTracer(Trend.TccSuite.TcSupportB.ITcTraceListener tccTracer)
        {
            TCC_Support.TcTrace.TcSwitch.Level = TraceLevel.Info;
            AddListener(tccTracer);
        }
        public void SetWarningTracer(Trend.TccSuite.TcSupportB.ITcTraceListener tccTracer)
        {
            TCC_Support.TcTrace.TcSwitch.Level = TraceLevel.Warning;
            AddListener(tccTracer);
        }
        public void SetErrorTracer(Trend.TccSuite.TcSupportB.ITcTraceListener tccTracer)
        {
            TCC_Support.TcTrace.TcSwitch.Level = TraceLevel.Error;
            AddListener(tccTracer);
        }
        public void SetVerboseTracer(Trend.TccSuite.TcSupportB.ITcTraceListener tccTracer)
        {
            TCC_Support.TcTrace.TcSwitch.Level = TraceLevel.Verbose;
            AddListener(tccTracer);
        }
        private void AddListener(Trend.TccSuite.TcSupportB.ITcTraceListener tccTracer)
        {
            TCC_Support.TcTrace.AddListener(tccTracer);
        }
    }
}
