namespace SimulGenericDevice
{
    partial class Form1
    {
        /// <summary>
        /// Variable nécessaire au concepteur.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Nettoyage des ressources utilisées.
        /// </summary>
        /// <param name="disposing">true si les ressources managées doivent être supprimées ; sinon, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Code généré par le Concepteur Windows Form

        /// <summary>
        /// Méthode requise pour la prise en charge du concepteur - ne modifiez pas
        /// le contenu de cette méthode avec l'éditeur de code.
        /// </summary>
        private void InitializeComponent()
        {
            this.HttpMethodBox = new System.Windows.Forms.ComboBox();
            this.Service = new System.Windows.Forms.GroupBox();
            this.SendService = new System.Windows.Forms.Button();
            this.bodyTemplate = new System.Windows.Forms.Label();
            this.BodyTemplateBox = new System.Windows.Forms.RichTextBox();
            this.label2 = new System.Windows.Forms.Label();
            this.contentTypeBox = new System.Windows.Forms.TextBox();
            this.URL = new System.Windows.Forms.Label();
            this.URLBox = new System.Windows.Forms.TextBox();
            this.label1 = new System.Windows.Forms.Label();
            this.Filebox = new System.Windows.Forms.GroupBox();
            this.SendFile = new System.Windows.Forms.Button();
            this.selectFile = new System.Windows.Forms.Button();
            this.file = new System.Windows.Forms.TextBox();
            this.openFileDialog1 = new System.Windows.Forms.OpenFileDialog();
            this.devioBox = new System.Windows.Forms.GroupBox();
            this.label4 = new System.Windows.Forms.Label();
            this.device = new System.Windows.Forms.TextBox();
            this.label3 = new System.Windows.Forms.Label();
            this.DevIOURL = new System.Windows.Forms.TextBox();
            this.DebugWin = new System.Windows.Forms.ListBox();
            this.groupBox1 = new System.Windows.Forms.GroupBox();
            this.Data = new System.Windows.Forms.GroupBox();
            this.SensorIdBox = new System.Windows.Forms.TextBox();
            this.ValeurBox = new System.Windows.Forms.TextBox();
            this.TimstampBox = new System.Windows.Forms.TextBox();
            this.Timestamp = new System.Windows.Forms.Label();
            this.ValueBox = new System.Windows.Forms.Label();
            this.SensorId = new System.Windows.Forms.Label();
            this.SendData = new System.Windows.Forms.Button();
            this.Service.SuspendLayout();
            this.Filebox.SuspendLayout();
            this.devioBox.SuspendLayout();
            this.groupBox1.SuspendLayout();
            this.Data.SuspendLayout();
            this.SuspendLayout();
            // 
            // HttpMethodBox
            // 
            this.HttpMethodBox.AutoCompleteMode = System.Windows.Forms.AutoCompleteMode.Append;
            this.HttpMethodBox.AutoCompleteSource = System.Windows.Forms.AutoCompleteSource.ListItems;
            this.HttpMethodBox.Cursor = System.Windows.Forms.Cursors.WaitCursor;
            this.HttpMethodBox.DisplayMember = "POST";
            this.HttpMethodBox.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
            this.HttpMethodBox.FormattingEnabled = true;
            this.HttpMethodBox.ImeMode = System.Windows.Forms.ImeMode.Off;
            this.HttpMethodBox.Items.AddRange(new object[] {
            "POST",
            "GET"});
            this.HttpMethodBox.Location = new System.Drawing.Point(106, 31);
            this.HttpMethodBox.Name = "HttpMethodBox";
            this.HttpMethodBox.Size = new System.Drawing.Size(121, 21);
            this.HttpMethodBox.TabIndex = 0;
            this.HttpMethodBox.Tag = "";
            this.HttpMethodBox.UseWaitCursor = true;
            this.HttpMethodBox.SelectedIndexChanged += new System.EventHandler(this.HttpMethodBox_SelectedIndexChanged);
            // 
            // Service
            // 
            this.Service.Controls.Add(this.SendService);
            this.Service.Controls.Add(this.bodyTemplate);
            this.Service.Controls.Add(this.BodyTemplateBox);
            this.Service.Controls.Add(this.label2);
            this.Service.Controls.Add(this.contentTypeBox);
            this.Service.Controls.Add(this.URL);
            this.Service.Controls.Add(this.HttpMethodBox);
            this.Service.Controls.Add(this.URLBox);
            this.Service.Controls.Add(this.label1);
            this.Service.Location = new System.Drawing.Point(38, 128);
            this.Service.Name = "Service";
            this.Service.Size = new System.Drawing.Size(801, 219);
            this.Service.TabIndex = 1;
            this.Service.TabStop = false;
            this.Service.Text = "Service";
            // 
            // SendService
            // 
            this.SendService.Location = new System.Drawing.Point(329, 185);
            this.SendService.Name = "SendService";
            this.SendService.Size = new System.Drawing.Size(140, 23);
            this.SendService.TabIndex = 8;
            this.SendService.Text = "SEND INFORMATIONS";
            this.SendService.UseVisualStyleBackColor = true;
            this.SendService.Click += new System.EventHandler(this.SendService_Click);
            // 
            // bodyTemplate
            // 
            this.bodyTemplate.AutoSize = true;
            this.bodyTemplate.Location = new System.Drawing.Point(17, 116);
            this.bodyTemplate.Name = "bodyTemplate";
            this.bodyTemplate.Size = new System.Drawing.Size(78, 13);
            this.bodyTemplate.TabIndex = 7;
            this.bodyTemplate.Text = "Body Template";
            // 
            // BodyTemplateBox
            // 
            this.BodyTemplateBox.Location = new System.Drawing.Point(106, 113);
            this.BodyTemplateBox.Name = "BodyTemplateBox";
            this.BodyTemplateBox.Size = new System.Drawing.Size(670, 66);
            this.BodyTemplateBox.TabIndex = 6;
            this.BodyTemplateBox.Text = "{ name : {sensor}, value : {value} }";
            // 
            // label2
            // 
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(17, 89);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(71, 13);
            this.label2.TabIndex = 5;
            this.label2.Text = "Content Type";
            // 
            // contentTypeBox
            // 
            this.contentTypeBox.Location = new System.Drawing.Point(106, 86);
            this.contentTypeBox.Name = "contentTypeBox";
            this.contentTypeBox.Size = new System.Drawing.Size(200, 20);
            this.contentTypeBox.TabIndex = 4;
            this.contentTypeBox.Text = "application/json";
            // 
            // URL
            // 
            this.URL.AutoSize = true;
            this.URL.Location = new System.Drawing.Point(17, 62);
            this.URL.Name = "URL";
            this.URL.Size = new System.Drawing.Size(29, 13);
            this.URL.TabIndex = 3;
            this.URL.Text = "URL";
            // 
            // URLBox
            // 
            this.URLBox.Location = new System.Drawing.Point(106, 59);
            this.URLBox.Name = "URLBox";
            this.URLBox.Size = new System.Drawing.Size(670, 20);
            this.URLBox.TabIndex = 2;
            this.URLBox.Text = "http://localhost:1881/MONITORING?{sensor}={value}";
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(17, 34);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(75, 13);
            this.label1.TabIndex = 1;
            this.label1.Text = "HTTP Method";
            // 
            // Filebox
            // 
            this.Filebox.Controls.Add(this.SendFile);
            this.Filebox.Controls.Add(this.selectFile);
            this.Filebox.Controls.Add(this.file);
            this.Filebox.Location = new System.Drawing.Point(38, 353);
            this.Filebox.Name = "Filebox";
            this.Filebox.Size = new System.Drawing.Size(801, 93);
            this.Filebox.TabIndex = 2;
            this.Filebox.TabStop = false;
            this.Filebox.Text = "File";
            // 
            // SendFile
            // 
            this.SendFile.Location = new System.Drawing.Point(329, 57);
            this.SendFile.Name = "SendFile";
            this.SendFile.Size = new System.Drawing.Size(140, 23);
            this.SendFile.TabIndex = 9;
            this.SendFile.Text = "SEND FILE";
            this.SendFile.UseVisualStyleBackColor = true;
            this.SendFile.Click += new System.EventHandler(this.SendFile_Click);
            // 
            // selectFile
            // 
            this.selectFile.Location = new System.Drawing.Point(696, 29);
            this.selectFile.Name = "selectFile";
            this.selectFile.Size = new System.Drawing.Size(80, 23);
            this.selectFile.TabIndex = 1;
            this.selectFile.Text = "Select";
            this.selectFile.UseVisualStyleBackColor = true;
            this.selectFile.Click += new System.EventHandler(this.selectFile_Click);
            // 
            // file
            // 
            this.file.Location = new System.Drawing.Point(20, 31);
            this.file.Name = "file";
            this.file.Size = new System.Drawing.Size(670, 20);
            this.file.TabIndex = 0;
            // 
            // openFileDialog1
            // 
            this.openFileDialog1.FileName = "openFileDialog1";
            // 
            // devioBox
            // 
            this.devioBox.Controls.Add(this.label4);
            this.devioBox.Controls.Add(this.device);
            this.devioBox.Controls.Add(this.label3);
            this.devioBox.Controls.Add(this.DevIOURL);
            this.devioBox.Location = new System.Drawing.Point(38, 34);
            this.devioBox.Name = "devioBox";
            this.devioBox.Size = new System.Drawing.Size(801, 88);
            this.devioBox.TabIndex = 3;
            this.devioBox.TabStop = false;
            this.devioBox.Text = "Devio Server";
            // 
            // label4
            // 
            this.label4.AutoSize = true;
            this.label4.Location = new System.Drawing.Point(17, 59);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(41, 13);
            this.label4.TabIndex = 10;
            this.label4.Text = "Device";
            // 
            // device
            // 
            this.device.Location = new System.Drawing.Point(106, 56);
            this.device.Name = "device";
            this.device.Size = new System.Drawing.Size(200, 20);
            this.device.TabIndex = 9;
            this.device.Text = "deviceId";
            // 
            // label3
            // 
            this.label3.AutoSize = true;
            this.label3.Location = new System.Drawing.Point(17, 34);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(29, 13);
            this.label3.TabIndex = 10;
            this.label3.Text = "URL";
            // 
            // DevIOURL
            // 
            this.DevIOURL.Location = new System.Drawing.Point(106, 31);
            this.DevIOURL.Name = "DevIOURL";
            this.DevIOURL.Size = new System.Drawing.Size(670, 20);
            this.DevIOURL.TabIndex = 9;
            this.DevIOURL.Text = "http://localhost:1880/DevIO/api/v1/";
            // 
            // DebugWin
            // 
            this.DebugWin.FormattingEnabled = true;
            this.DebugWin.Location = new System.Drawing.Point(20, 20);
            this.DebugWin.Name = "DebugWin";
            this.DebugWin.Size = new System.Drawing.Size(756, 147);
            this.DebugWin.TabIndex = 4;
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.DebugWin);
            this.groupBox1.Location = new System.Drawing.Point(38, 620);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Size = new System.Drawing.Size(801, 185);
            this.groupBox1.TabIndex = 10;
            this.groupBox1.TabStop = false;
            this.groupBox1.Text = "Reception";
            // 
            // Data
            // 
            this.Data.Controls.Add(this.SensorIdBox);
            this.Data.Controls.Add(this.ValeurBox);
            this.Data.Controls.Add(this.TimstampBox);
            this.Data.Controls.Add(this.Timestamp);
            this.Data.Controls.Add(this.ValueBox);
            this.Data.Controls.Add(this.SensorId);
            this.Data.Controls.Add(this.SendData);
            this.Data.Location = new System.Drawing.Point(38, 452);
            this.Data.Name = "Data";
            this.Data.Size = new System.Drawing.Size(801, 166);
            this.Data.TabIndex = 11;
            this.Data.TabStop = false;
            this.Data.Text = "Data";
            // 
            // SensorIdBox
            // 
            this.SensorIdBox.Location = new System.Drawing.Point(106, 34);
            this.SensorIdBox.Name = "SensorIdBox";
            this.SensorIdBox.Size = new System.Drawing.Size(200, 20);
            this.SensorIdBox.TabIndex = 17;
            this.SensorIdBox.Text = "SensorId";
            // 
            // ValeurBox
            // 
            this.ValeurBox.Location = new System.Drawing.Point(106, 63);
            this.ValeurBox.Name = "ValeurBox";
            this.ValeurBox.Size = new System.Drawing.Size(200, 20);
            this.ValeurBox.TabIndex = 16;
            this.ValeurBox.Text = "Valeur";
            // 
            // TimstampBox
            // 
            this.TimstampBox.Location = new System.Drawing.Point(106, 94);
            this.TimstampBox.Name = "TimstampBox";
            this.TimstampBox.Size = new System.Drawing.Size(200, 20);
            this.TimstampBox.TabIndex = 15;
            // 
            // Timestamp
            // 
            this.Timestamp.AutoSize = true;
            this.Timestamp.Location = new System.Drawing.Point(17, 98);
            this.Timestamp.Name = "Timestamp";
            this.Timestamp.Size = new System.Drawing.Size(58, 13);
            this.Timestamp.TabIndex = 13;
            this.Timestamp.Text = "Timestamp";
            // 
            // ValueBox
            // 
            this.ValueBox.AutoSize = true;
            this.ValueBox.Location = new System.Drawing.Point(17, 66);
            this.ValueBox.Name = "ValueBox";
            this.ValueBox.Size = new System.Drawing.Size(34, 13);
            this.ValueBox.TabIndex = 12;
            this.ValueBox.Text = "Value";
            // 
            // SensorId
            // 
            this.SensorId.AutoSize = true;
            this.SensorId.Location = new System.Drawing.Point(17, 38);
            this.SensorId.Name = "SensorId";
            this.SensorId.Size = new System.Drawing.Size(40, 13);
            this.SensorId.TabIndex = 11;
            this.SensorId.Text = "Sensor";
            // 
            // SendData
            // 
            this.SendData.Location = new System.Drawing.Point(329, 131);
            this.SendData.Name = "SendData";
            this.SendData.Size = new System.Drawing.Size(140, 23);
            this.SendData.TabIndex = 9;
            this.SendData.Text = "SEND DATA";
            this.SendData.UseVisualStyleBackColor = true;
            this.SendData.Click += new System.EventHandler(this.SendData_Click);
            // 
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(875, 820);
            this.Controls.Add(this.Data);
            this.Controls.Add(this.groupBox1);
            this.Controls.Add(this.devioBox);
            this.Controls.Add(this.Filebox);
            this.Controls.Add(this.Service);
            this.Name = "Form1";
            this.Text = "Generic Device Simulator";
            this.Load += new System.EventHandler(this.Form1_Load);
            this.Service.ResumeLayout(false);
            this.Service.PerformLayout();
            this.Filebox.ResumeLayout(false);
            this.Filebox.PerformLayout();
            this.devioBox.ResumeLayout(false);
            this.devioBox.PerformLayout();
            this.groupBox1.ResumeLayout(false);
            this.Data.ResumeLayout(false);
            this.Data.PerformLayout();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.GroupBox Service;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.Label URL;
        private System.Windows.Forms.TextBox URLBox;
        private System.Windows.Forms.ComboBox HttpMethodBox;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.TextBox contentTypeBox;
        private System.Windows.Forms.Button SendService;
        private System.Windows.Forms.Label bodyTemplate;
        private System.Windows.Forms.RichTextBox BodyTemplateBox;
        private System.Windows.Forms.GroupBox Filebox;
        private System.Windows.Forms.Button selectFile;
        private System.Windows.Forms.TextBox file;
        private System.Windows.Forms.OpenFileDialog openFileDialog1;
        private System.Windows.Forms.Button SendFile;
        private System.Windows.Forms.GroupBox devioBox;
        private System.Windows.Forms.Label label3;
        private System.Windows.Forms.TextBox DevIOURL;
        private System.Windows.Forms.Label label4;
        private System.Windows.Forms.TextBox device;
        private System.Windows.Forms.ListBox DebugWin;
        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.GroupBox Data;
        private System.Windows.Forms.Button SendData;
        private System.Windows.Forms.Label Timestamp;
        private System.Windows.Forms.Label ValueBox;
        private System.Windows.Forms.Label SensorId;
        private System.Windows.Forms.TextBox SensorIdBox;
        private System.Windows.Forms.TextBox ValeurBox;
        private System.Windows.Forms.TextBox TimstampBox;


    }
}

