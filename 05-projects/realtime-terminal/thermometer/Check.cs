using System;
class Check {
    static void Main(){
        bool[] checks={
            MonitorForm.NewConnection("","COM6","","DAP",0,132),
            MonitorForm.NewConnection("COM6","COM6","DAP","DAP",132,133),
            !MonitorForm.NewConnection("COM6","COM6","DAP","DAP",133,133),
            MonitorForm.NewConnection("COM6","COM6","DAP","USB-C",133,133),
            MonitorForm.NewConnection("COM6","","DAP","",133,133),
            MonitorForm.NewConnection("COM6","COM9","DAP","DAP",133,134),
            MonitorForm.Restarted(343,6),
            !MonitorForm.Restarted(65535,0),
            !MonitorForm.Restarted(100,101),
            !MonitorForm.Restarted(100,100)
        };
        for(int i=0;i<checks.Length;i++)if(!checks[i])throw new Exception("check "+i);
        Console.WriteLine("passed "+checks.Length);
    }
}
