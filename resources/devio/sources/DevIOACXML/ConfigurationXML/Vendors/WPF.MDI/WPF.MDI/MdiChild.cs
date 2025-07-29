using System;
using System.ComponentModel;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Input;
using System.Windows.Markup;
using System.Windows.Media;
using System.Linq;
using WPF.MDI.Event;

namespace WPF.MDI
{
    [ContentProperty("Content")]
    public class MdiChild : Control
    {
        #region Dependency Properties

        /// <summary>
        /// Identifies the WPF.MDI.MdiChild.ContentProperty dependency property.
        /// </summary>
        /// <returns>The identifier for the WPF.MDI.MdiChild.ContentProperty property.</returns>
        public static readonly DependencyProperty ContentProperty =
            DependencyProperty.Register("Content", typeof(UIElement), typeof(MdiChild));

        /// <summary>
        /// Identifies the WPF.MDI.MdiChild.TitleProperty dependency property.
        /// </summary>
        /// <returns>The identifier for the WPF.MDI.MdiChild.TitleProperty property.</returns>
        public static readonly DependencyProperty TitleProperty =
            DependencyProperty.Register("Title", typeof(string), typeof(MdiChild));

        /// <summary>
        /// Identifies the WPF.MDI.MdiChild.IconProperty dependency property.
        /// </summary>
        /// <returns>The identifier for the WPF.MDI.MdiChild.IconProperty property.</returns>
        public static readonly DependencyProperty IconProperty =
            DependencyProperty.Register("Icon", typeof(ImageSource), typeof(MdiChild));

        /// <summary>
        /// Identifies the WPF.MDI.MdiChild.ShowIconProperty dependency property.
        /// </summary>
        /// <returns>The identifier for the WPF.MDI.MdiChild.ShowIconProperty property.</returns>
        public static readonly DependencyProperty ShowIconProperty =
            DependencyProperty.Register("ShowIcon", typeof(bool), typeof(MdiChild),
            new UIPropertyMetadata(true));

        /// <summary>
        /// Identifies the WPF.MDI.MdiChild.ResizableProperty dependency property.
        /// </summary>
        /// <returns>The identifier for the WPF.MDI.MdiChild.ResizableProperty property.</returns>
        public static readonly DependencyProperty ResizableProperty =
            DependencyProperty.Register("Resizable", typeof(bool), typeof(MdiChild),
            new UIPropertyMetadata(true));

        /// <summary>
        /// Identifies the WPF.MDI.MdiChild.FocusedProperty dependency property.
        /// </summary>
        /// <returns>The identifier for the WPF.MDI.MdiChild.FocusedProperty property.</returns>
        public static readonly DependencyProperty FocusedProperty =
            DependencyProperty.Register("Focused", typeof(bool), typeof(MdiChild),
            new UIPropertyMetadata(false, new PropertyChangedCallback(FocusedValueChanged)));

        /// <summary>
        /// Identifies the WPF.MDI.MdiChild.SelectedProperty dependency property.
        /// </summary>
        /// <returns>The identifier for the WPF.MDI.MdiChild.SelectedProperty property.</returns>
        public static readonly DependencyProperty SelectedProperty =
            DependencyProperty.Register("Selected", typeof(bool), typeof(MdiChild),
            new UIPropertyMetadata(false, new PropertyChangedCallback(SelectedValueChanged)));

        /// <summary>
        /// Identifies the WPF.MDI.MdiChild.MinimizeBoxProperty dependency property.
        /// </summary>
        /// <returns>The identifier for the WPF.MDI.MdiChild.MinimizeBoxProperty property.</returns>
        public static readonly DependencyProperty MinimizeBoxProperty =
            DependencyProperty.Register("MinimizeBox", typeof(bool), typeof(MdiChild),
            new UIPropertyMetadata(true, new PropertyChangedCallback(MinimizeBoxValueChanged)));

        /// <summary>
        /// Identifies the WPF.MDI.MdiChild.MaximizeBoxProperty dependency property.
        /// </summary>
        /// <returns>The identifier for the WPF.MDI.MdiChild.MaximizeBoxProperty property.</returns>
        public static readonly DependencyProperty MaximizeBoxProperty =
            DependencyProperty.Register("MaximizeBox", typeof(bool), typeof(MdiChild),
            new UIPropertyMetadata(true, new PropertyChangedCallback(MaximizeBoxValueChanged)));

        /// <summary>
        /// Identifies the WPF.MDI.MdiChild.WindowStateProperty dependency property.
        /// </summary>
        /// <returns>The identifier for the WPF.MDI.MdiChild.WindowStateProperty property.</returns>
        public static readonly DependencyProperty WindowStateProperty =
            DependencyProperty.Register("WindowState", typeof(WindowState), typeof(MdiChild),
            new UIPropertyMetadata(WindowState.Normal, new PropertyChangedCallback(WindowStateValueChanged)));

        #endregion

        #region Depedency Events

        /// <summary>
        /// Identifies the WPF.MDI.MdiChild.ClosingEvent routed event.
        /// </summary>
        /// <returns>The identifier for the WPF.MDI.MdiChild.ClosingEvent routed event.</returns>
        public static readonly RoutedEvent ClosingEvent =
            EventManager.RegisterRoutedEvent("Closing", RoutingStrategy.Bubble, typeof(ClosingEventArgs), typeof(MdiChild));

        /// <summary>
        /// Identifies the WPF.MDI.MdiChild.ClosedEvent routed event.
        /// </summary>
        /// <returns>The identifier for the WPF.MDI.MdiChild.ClosedEvent routed event.</returns>
        public static readonly RoutedEvent ClosedEvent =
            EventManager.RegisterRoutedEvent("Closed", RoutingStrategy.Bubble, typeof(RoutedEventArgs), typeof(MdiChild));

        #endregion

        #region Property Accessors

        /// <summary>
        /// Gets or sets the content.
        /// This is a dependency property.
        /// </summary>
        /// <value>The content.</value>
        public UIElement Content
        {
            get { return (UIElement)GetValue(ContentProperty); }
            set { SetValue(ContentProperty, value); }
        }

        /// <summary>
        /// Gets or sets the window title.
        /// This is a dependency property.
        /// </summary>
        /// <value>The window title.</value>
        public string Title
        {
            get { return (string)GetValue(TitleProperty); }
            set { SetValue(TitleProperty, value); }
        }

        /// <summary>
        /// Gets or sets the window icon.
        /// This is a dependency property.
        /// </summary>
        /// <value>The window icon.</value>
        public ImageSource Icon
        {
            get { return (ImageSource)GetValue(IconProperty); }
            set { SetValue(IconProperty, value); }
        }

        /// <summary>
        /// Gets or sets a value indicating whether to [show the window icon].
        /// This is a dependency property.
        /// </summary>
        /// <value><c>true</c> if [show the window icon]; otherwise, <c>false</c>.</value>
        public bool ShowIcon
        {
            get { return (bool)GetValue(ShowIconProperty); }
            set { SetValue(ShowIconProperty, value); }
        }

        /// <summary>
        /// Gets or sets a value indicating whether the [window is resizable].
        /// This is a dependency property.
        /// </summary>
        /// <value><c>true</c> if [window is resizable]; otherwise, <c>false</c>.</value>
        public bool Resizable
        {
            get { return (bool)GetValue(ResizableProperty); }
            set { SetValue(ResizableProperty, value); }
        }

        /// <summary>
        /// Gets or sets a value indicating whether the [window is focused].
        /// This is a dependency property.
        /// </summary>
        /// <value><c>true</c> if [window is focused]; otherwise, <c>false</c>.</value>
        public bool Focused
        {
            get { return (bool)GetValue(FocusedProperty); }
            set { SetValue(FocusedProperty, value); }
        }

        /// <summary>
        /// Gets or sets a value indicating whether the [window is selected].
        /// This is a dependency property.
        /// </summary>
        /// <value><c>true</c> if [window is selected]; otherwise, <c>false</c>.</value>
        public bool Selected
        {
            get { return (bool)GetValue(SelectedProperty); }
            set { SetValue(SelectedProperty, value); }
        }

        /// <summary>
        /// Gets or sets a value indicating whether to [show the minimize box button].
        /// This is a dependency property.
        /// </summary>
        /// <value><c>true</c> if [show the minimize box button]; otherwise, <c>false</c>.</value>
        public bool MinimizeBox
        {
            get { return (bool)GetValue(MinimizeBoxProperty); }
            set { SetValue(MinimizeBoxProperty, value); }
        }

        /// <summary>
        /// Gets or sets a value indicating whether to [show the maximize box button].
        /// This is a dependency property.
        /// </summary>
        /// <value><c>true</c> if [show the maximize box button]; otherwise, <c>false</c>.</value>
        public bool MaximizeBox
        {
            get { return (bool)GetValue(MaximizeBoxProperty); }
            set { SetValue(MaximizeBoxProperty, value); }
        }

        /// <summary>
        /// Gets or sets the state of the window.
        /// This is a dependency property.
        /// </summary>
        /// <value>The state of the window.</value>
        public WindowState WindowState
        {
            get { return (WindowState)GetValue(WindowStateProperty); }
            set
            {
                originalWindowState = WindowState;
                SetValue(WindowStateProperty, value);
            }
        }

        #endregion

        #region Event Accessors

        public event RoutedEventHandler Closing
        {
            add { AddHandler(ClosingEvent, value); }
            remove { RemoveHandler(ClosingEvent, value); }
        }

        public event RoutedEventHandler Closed
        {
            add { AddHandler(ClosedEvent, value); }
            remove { RemoveHandler(ClosedEvent, value); }
        }

        #endregion

        #region Member Declarations

        #region Top Buttons

        private Button minimizeButton;

        private Button maximizeButton;

        private Button closeButton;

        #endregion

        /// <summary>
        /// Gets or sets the container.
        /// </summary>
        /// <value>The container.</value>
        public MdiContainer Container { get; private set; }

        private Rect originalDimension;
        private double originalMinWidth;
        private double originalMinHeight;
        private WindowState originalWindowState = WindowState.Normal;

        private int minimizedWindowIndex;
        private static System.Collections.ObjectModel.ObservableCollection<int> minimizedWindowsIndexList = new System.Collections.ObjectModel.ObservableCollection<int>();

        #endregion

        /// <summary>
        /// Initializes the <see cref="MdiChild"/> class.
        /// </summary>
        static MdiChild()
        {
            DefaultStyleKeyProperty.OverrideMetadata(typeof(MdiChild), new FrameworkPropertyMetadata(typeof(MdiChild)));
        }

        /// <summary>
        /// Initializes a new instance of the <see cref="MdiChild"/> class.
        /// </summary>
        public MdiChild()
        {
            Loaded += new RoutedEventHandler(MdiChild_Loaded);
            GotFocus += new RoutedEventHandler(MdiChild_GotFocus);
            LostFocus += new RoutedEventHandler(MdiChild_LostFocus);
        }

        #region Control Events

        /// <summary>
        /// Handles the Loaded event of the MdiChild control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Windows.RoutedEventArgs"/> instance containing the event data.</param>
        private void MdiChild_Loaded(object sender, RoutedEventArgs e)
        {
            FrameworkElement currentControl = this;

            while (currentControl != null && currentControl.GetType() != typeof(MdiContainer))
                currentControl = (FrameworkElement)currentControl.Parent;

            if (currentControl != null)
            {
                Container = (MdiContainer)currentControl;

                if (WindowState != WindowState.Maximized)
                {
                    if (Container.Children.Count(child => child != this && child.WindowState == WindowState.Maximized) > 0)
                        WindowState = WindowState.Maximized;
                }
            }
            else
                throw new Exception("Unable to find MdiContainer parent.");
        }

        /// <summary>
        /// Handles the GotFocus event of the MdiChild control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Windows.RoutedEventArgs"/> instance containing the event data.</param>
        private void MdiChild_GotFocus(object sender, RoutedEventArgs e)
        {
            Focus();
            Selected = true;
            Container.Title = Container.OriginalTitle + " - " + Title;
        }

        private void MdiChild_LostFocus(object sender, RoutedEventArgs e)
        {
            Selected = false;

            if (Container.Children.Count(child => child.Selected == true) == 0)
                Container.Title = Container.OriginalTitle;
        }


        #endregion

        #region Control Overrides

        /// <summary>
        /// When overridden in a derived class, is invoked whenever application code or internal processes call <see cref="M:System.Windows.FrameworkElement.ApplyTemplate"/>.
        /// </summary>
        public override void OnApplyTemplate()
        {
            base.OnApplyTemplate();

            minimizeButton = (Button)Template.FindName("MinimizeButton", this);
            maximizeButton = (Button)Template.FindName("MaximizeButton", this);
            closeButton = (Button)Template.FindName("CloseButton", this);

            if (minimizeButton != null)
                minimizeButton.Click += new RoutedEventHandler(minimizeButton_Click);

            if (maximizeButton != null)
                maximizeButton.Click += new RoutedEventHandler(maximizeButton_Click);

            if (closeButton != null)
                closeButton.Click += new RoutedEventHandler(closeButton_Click);

            Thumb dragThumb = (Thumb)Template.FindName("DragThumb", this);

            if (dragThumb != null)
            {
                dragThumb.DragStarted += new DragStartedEventHandler(Thumb_DragStarted);
                dragThumb.DragDelta += new DragDeltaEventHandler(dragThumb_DragDelta);

                dragThumb.MouseDoubleClick += (sender, e) =>
                {
                    if (WindowState == WindowState.Minimized)
                        minimizeButton_Click(null, null);
                    else if (WindowState == WindowState.Normal)
                        maximizeButton_Click(null, null);
                };
            }

            Thumb resizeLeft = (Thumb)Template.FindName("ResizeLeft", this);
            Thumb resizeTopLeft = (Thumb)Template.FindName("ResizeTopLeft", this);
            Thumb resizeTop = (Thumb)Template.FindName("ResizeTop", this);
            Thumb resizeTopRight = (Thumb)Template.FindName("ResizeTopRight", this);
            Thumb resizeRight = (Thumb)Template.FindName("ResizeRight", this);
            Thumb resizeBottomRight = (Thumb)Template.FindName("ResizeBottomRight", this);
            Thumb resizeBottom = (Thumb)Template.FindName("ResizeBottom", this);
            Thumb resizeBottomLeft = (Thumb)Template.FindName("ResizeBottomLeft", this);

            if (resizeLeft != null)
            {
                resizeLeft.DragStarted += new DragStartedEventHandler(Thumb_DragStarted);
                resizeLeft.DragDelta += new DragDeltaEventHandler(ResizeLeft_DragDelta);
            }

            if (resizeTop != null)
            {
                resizeTop.DragStarted += new DragStartedEventHandler(Thumb_DragStarted);
                resizeTop.DragDelta += new DragDeltaEventHandler(ResizeTop_DragDelta);
            }

            if (resizeRight != null)
            {
                resizeRight.DragStarted += new DragStartedEventHandler(Thumb_DragStarted);
                resizeRight.DragDelta += new DragDeltaEventHandler(ResizeRight_DragDelta);
            }

            if (resizeBottom != null)
            {
                resizeBottom.DragStarted += new DragStartedEventHandler(Thumb_DragStarted);
                resizeBottom.DragDelta += new DragDeltaEventHandler(ResizeBottom_DragDelta);
            }

            if (resizeTopLeft != null)
            {
                resizeTopLeft.DragStarted += new DragStartedEventHandler(Thumb_DragStarted);

                resizeTopLeft.DragDelta += (sender, e) =>
                {
                    ResizeTop_DragDelta(null, e);
                    ResizeLeft_DragDelta(null, e);

                    Container.InvalidateSize();
                };
            }

            if (resizeTopRight != null)
            {
                resizeTopRight.DragStarted += new DragStartedEventHandler(Thumb_DragStarted);

                resizeTopRight.DragDelta += (sender, e) =>
                {
                    ResizeTop_DragDelta(null, e);
                    ResizeRight_DragDelta(null, e);

                    Container.InvalidateSize();
                };
            }

            if (resizeBottomRight != null)
            {
                resizeBottomRight.DragStarted += new DragStartedEventHandler(Thumb_DragStarted);

                resizeBottomRight.DragDelta += (sender, e) =>
                {
                    ResizeBottom_DragDelta(null, e);
                    ResizeRight_DragDelta(null, e);

                    Container.InvalidateSize();
                };
            }

            if (resizeBottomLeft != null)
            {
                resizeBottomLeft.DragStarted += new DragStartedEventHandler(Thumb_DragStarted);

                resizeBottomLeft.DragDelta += (sender, e) =>
                {
                    ResizeBottom_DragDelta(null, e);
                    ResizeLeft_DragDelta(null, e);

                    Container.InvalidateSize();
                };
            }

            MinimizeBoxValueChanged(this, new DependencyPropertyChangedEventArgs(MinimizeBoxProperty, true, MinimizeBox));
            MaximizeBoxValueChanged(this, new DependencyPropertyChangedEventArgs(MaximizeBoxProperty, true, MaximizeBox));
        }

        /// <summary>
        /// Invoked when an unhandled <see cref="E:System.Windows.Input.Mouse.MouseDown"/> attached event reaches an element in its route that is derived from this class. Implement this method to add class handling for this event.
        /// </summary>
        /// <param name="e">The <see cref="T:System.Windows.Input.MouseButtonEventArgs"/> that contains the event data. This event data reports details about the mouse button that was pressed and the handled state.</param>
        protected override void OnMouseDown(MouseButtonEventArgs e)
        {
            base.OnMouseDown(e);

            Focused = true;
        }

        #endregion

        #region Top Button Events

        /// <summary>
        /// Handles the Click event of the minimizeButton control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Windows.RoutedEventArgs"/> instance containing the event data.</param>
        private void minimizeButton_Click(object sender, RoutedEventArgs e)
        {
            if (WindowState == WindowState.Minimized)
            {
                if (Container.Children.Count(child => child.WindowState == System.Windows.WindowState.Maximized) > 0)
                    WindowState = WindowState.Maximized;
                else
                    WindowState = originalWindowState;
            }
            else if (WindowState == WindowState.Maximized)
            {
                foreach (MdiChild child in Container.Children.Where(c => c.WindowState == System.Windows.WindowState.Maximized))
                        child.WindowState = WindowState.Minimized;
            }
            else // Normal
                WindowState = WindowState.Minimized;
        }

        /// <summary>
        /// Handles the Click event of the maximizeButton control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Windows.RoutedEventArgs"/> instance containing the event data.</param>
        private void maximizeButton_Click(object sender, RoutedEventArgs e)
        {
            if (WindowState == WindowState.Maximized)
            {
                foreach (MdiChild child in Container.Children.Where(c => c.WindowState == System.Windows.WindowState.Maximized))
                        child.WindowState = WindowState.Normal;
            }
            else
                WindowState = WindowState.Maximized;
        }

        /// <summary>
        /// Handles the Click event of the closeButton control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Windows.RoutedEventArgs"/> instance containing the event data.</param>
        private void closeButton_Click(object sender, RoutedEventArgs e)
        {
            if (WindowState == WindowState.Minimized)
                minimizedWindowsIndexList.Remove(minimizedWindowIndex);

            if (Focused)
                Container.Unfocus(this);

            ClosingEventArgs eventArgs = new ClosingEventArgs(ClosingEvent);
            RaiseEvent(eventArgs);

            if (eventArgs.Cancel)
                return;

            Close();

            RaiseEvent(new RoutedEventArgs(ClosedEvent));
        }

        #endregion

        #region Thumb Events

        /// <summary>
        /// Handles the DragStarted event of the Thumb control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Windows.Controls.Primitives.DragStartedEventArgs"/> instance containing the event data.</param>
        private void Thumb_DragStarted(object sender, DragStartedEventArgs e)
        {
            if (!Focused)
                Focused = true;
        }

        /// <summary>
        /// Handles the DragDelta event of the ResizeLeft control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Windows.Controls.Primitives.DragDeltaEventArgs"/> instance containing the event data.</param>
        private void ResizeLeft_DragDelta(object sender, DragDeltaEventArgs e)
        {
            if (ActualWidth == MinWidth && e.HorizontalChange > 0)
                return;

            double leftPosition = Canvas.GetLeft(this);
            if (leftPosition == 0 && e.HorizontalChange < 0)
                return;

            double horizontalChange = e.HorizontalChange;
            if (leftPosition + horizontalChange < 0)
                horizontalChange = -leftPosition;

            Width = Math.Max(ActualWidth - horizontalChange, MinWidth);
            Canvas.SetLeft(this, Canvas.GetLeft(this) + ActualWidth - Width);

            if (sender != null)
                Container.InvalidateSize();
        }

        /// <summary>
        /// Handles the DragDelta event of the ResizeTop control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Windows.Controls.Primitives.DragDeltaEventArgs"/> instance containing the event data.</param>
        private void ResizeTop_DragDelta(object sender, DragDeltaEventArgs e)
        {
            if (ActualHeight == MinHeight && e.VerticalChange > 0)
                return;

            double topPosition = Canvas.GetTop(this);
            if (topPosition == 0 && e.VerticalChange < 0)
                return;

            double verticalChange = e.VerticalChange;
            if (topPosition + verticalChange < 0)
                verticalChange = -topPosition;

            Height = Math.Max(ActualHeight - verticalChange, MinHeight);
            Canvas.SetTop(this, Canvas.GetTop(this) + ActualHeight - Height);

            if (sender != null)
                Container.InvalidateSize();
        }

        /// <summary>
        /// Handles the DragDelta event of the ResizeRight control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Windows.Controls.Primitives.DragDeltaEventArgs"/> instance containing the event data.</param>
        private void ResizeRight_DragDelta(object sender, DragDeltaEventArgs e)
        {
            if (ActualWidth == MinWidth && e.HorizontalChange < 0)
                return;

            Width = Math.Max(ActualWidth + e.HorizontalChange, MinWidth);

            if (sender != null)
                Container.InvalidateSize();
        }

        /// <summary>
        /// Handles the DragDelta event of the ResizeBottom control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Windows.Controls.Primitives.DragDeltaEventArgs"/> instance containing the event data.</param>
        private void ResizeBottom_DragDelta(object sender, DragDeltaEventArgs e)
        {
            if (ActualHeight == MinHeight && e.VerticalChange < 0)
                return;

            Height = Math.Max(ActualHeight + e.VerticalChange, MinHeight);

            if (sender != null)
                Container.InvalidateSize();
        }

        #endregion

        #region Control Drag Event

        /// <summary>
        /// Handles the DragDelta event of the dragThumb control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Windows.Controls.Primitives.DragDeltaEventArgs"/> instance containing the event data.</param>
        private void dragThumb_DragDelta(object sender, DragDeltaEventArgs e)
        {
            if (WindowState == WindowState.Maximized)
                return;

            double leftPosition = Canvas.GetLeft(this);
            bool horizontalMovement = true;
            if (leftPosition == 0 && e.HorizontalChange < 0 || e.HorizontalChange == 0)
                horizontalMovement = false;
            else
            {
                if (leftPosition + e.HorizontalChange >= 0)
                    Canvas.SetLeft(this, leftPosition + e.HorizontalChange);
                else if (leftPosition > 0)
                    Canvas.SetLeft(this, 0);
            }


            double topPosition = Canvas.GetTop(this);
            bool verticalMovement = true;
            if (topPosition == 0 && e.VerticalChange < 0 || e.VerticalChange == 0)
                verticalMovement = false;
            else
            {
                if (topPosition + e.VerticalChange >= 0)
                    Canvas.SetTop(this, topPosition + e.VerticalChange);
                else if (topPosition > 0)
                    Canvas.SetTop(this, 0);
            }

            if (horizontalMovement || verticalMovement)
                Container.InvalidateSize();
        }

        #endregion

        #region Dependency Property Events

        /// <summary>
        /// Dependency property event once the focused value has changed.
        /// </summary>
        /// <param name="sender">The sender.</param>
        /// <param name="e">The <see cref="System.Windows.DependencyPropertyChangedEventArgs"/> instance containing the event data.</param>
        private static void FocusedValueChanged(DependencyObject sender, DependencyPropertyChangedEventArgs e)
        {
            if ((bool)e.NewValue == (bool)e.OldValue)
                return;

            MdiChild mdiChild = (MdiChild)sender;
            bool focused = (bool)e.NewValue;

            if (focused)
                mdiChild.RaiseEvent(new RoutedEventArgs(GotFocusEvent, mdiChild));
            else
                mdiChild.RaiseEvent(new RoutedEventArgs(LostFocusEvent, mdiChild));
        }

        private static void SelectedValueChanged(DependencyObject sender, DependencyPropertyChangedEventArgs e)
        {
            if ((bool)e.NewValue == (bool)e.OldValue)
                return;

            MdiChild mdiChild = (MdiChild)sender;
            bool selected = (bool)e.NewValue;

            if (mdiChild.Focused != selected)
            {
                if (selected)
                {
                    if (mdiChild.WindowState != WindowState.Maximized)
                    {
                        if (mdiChild.Container.Children.Count(child => child != mdiChild && child.WindowState == WindowState.Maximized) > 0)
                            mdiChild.WindowState = WindowState.Maximized;
                        else if (mdiChild.WindowState == WindowState.Minimized)
                            mdiChild.WindowState = WindowState.Normal;
                    }
                }

                mdiChild.Focused = selected;
            }
        }

        /// <summary>
        /// Dependency property event once the minimize box value has changed.
        /// </summary>
        /// <param name="sender">The sender.</param>
        /// <param name="e">The <see cref="System.Windows.DependencyPropertyChangedEventArgs"/> instance containing the event data.</param>
        private static void MinimizeBoxValueChanged(DependencyObject sender, DependencyPropertyChangedEventArgs e)
        {
            MdiChild mdiChild = (MdiChild)sender;
            bool visible = (bool)e.NewValue;

            if (visible)
            {
                bool maximizeVisible = true;

                if (mdiChild.maximizeButton != null)
                    maximizeVisible = mdiChild.maximizeButton.Visibility == Visibility.Visible;

                if (mdiChild.minimizeButton != null)
                    mdiChild.minimizeButton.IsEnabled = true;

                if (!maximizeVisible)
                {
                    if (mdiChild.minimizeButton != null)
                        mdiChild.minimizeButton.Visibility = Visibility.Visible;

                    if (mdiChild.maximizeButton != null)
                        mdiChild.maximizeButton.Visibility = Visibility.Visible;
                }
            }
            else
            {
                bool maximizeEnabled = true;

                if (mdiChild.maximizeButton != null)
                    maximizeEnabled = mdiChild.maximizeButton.IsEnabled;

                if (mdiChild.minimizeButton != null)
                    mdiChild.minimizeButton.IsEnabled = false;

                if (!maximizeEnabled)
                {
                    if (mdiChild.minimizeButton != null)
                        mdiChild.minimizeButton.Visibility = Visibility.Hidden;

                    if (mdiChild.maximizeButton != null)
                        mdiChild.maximizeButton.Visibility = Visibility.Hidden;
                }
            }
        }

        /// <summary>
        /// Dependency property event once the maximize box value has changed.
        /// </summary>
        /// <param name="sender">The sender.</param>
        /// <param name="e">The <see cref="System.Windows.DependencyPropertyChangedEventArgs"/> instance containing the event data.</param>
        private static void MaximizeBoxValueChanged(DependencyObject sender, DependencyPropertyChangedEventArgs e)
        {
            MdiChild mdiChild = (MdiChild)sender;
            bool visible = (bool)e.NewValue;

            if (visible)
            {
                bool minimizeVisible = true;

                if (mdiChild.minimizeButton != null)
                    minimizeVisible = mdiChild.minimizeButton.Visibility == Visibility.Visible;

                if (mdiChild.maximizeButton != null)
                    mdiChild.maximizeButton.IsEnabled = true;

                if (!minimizeVisible)
                {
                    if (mdiChild.minimizeButton != null)
                        mdiChild.minimizeButton.Visibility = Visibility.Visible;

                    if (mdiChild.maximizeButton != null)
                        mdiChild.maximizeButton.Visibility = Visibility.Visible;
                }
            }
            else
            {
                bool minimizeEnabled = true;

                if (mdiChild.minimizeButton != null)
                    minimizeEnabled = mdiChild.minimizeButton.IsEnabled;

                if (mdiChild.maximizeButton != null)
                    mdiChild.maximizeButton.IsEnabled = false;

                if (!minimizeEnabled)
                {
                    if (mdiChild.minimizeButton != null)
                        mdiChild.minimizeButton.Visibility = Visibility.Hidden;

                    if (mdiChild.maximizeButton != null)
                        mdiChild.maximizeButton.Visibility = Visibility.Hidden;
                }
            }
        }

        /// <summary>
        /// Dependency property event once the windows state value has changed.
        /// </summary>
        /// <param name="sender">The sender.</param>
        /// <param name="e">The <see cref="System.Windows.DependencyPropertyChangedEventArgs"/> instance containing the event data.</param>
        private static void WindowStateValueChanged(DependencyObject sender, DependencyPropertyChangedEventArgs e)
        {
            MdiChild mdiChild = (MdiChild)sender;
            WindowState previousWindowState = (WindowState)e.OldValue;
            WindowState windowState = (WindowState)e.NewValue;

            if (mdiChild.Container == null)
                return;

            if (previousWindowState == WindowState.Maximized)
            {
                ((ScrollViewer)mdiChild.Container.Content).HorizontalScrollBarVisibility = ScrollBarVisibility.Auto;
                ((ScrollViewer)mdiChild.Container.Content).VerticalScrollBarVisibility = ScrollBarVisibility.Auto;
            }

            switch (windowState)
            {
                case WindowState.Normal:
                    {
                        Canvas.SetLeft(mdiChild, mdiChild.originalDimension.X);
                        Canvas.SetTop(mdiChild, mdiChild.originalDimension.Y);

                        mdiChild.MinWidth = mdiChild.originalMinWidth;
                        mdiChild.MinHeight = mdiChild.originalMinHeight;
                        mdiChild.Width = mdiChild.originalDimension.Width;
                        mdiChild.Height = mdiChild.originalDimension.Height;

                        if (previousWindowState == WindowState.Minimized)
                        {
                            minimizedWindowsIndexList.Remove(mdiChild.minimizedWindowIndex);
                        }
                    }
                    break;
                case WindowState.Minimized:
                    {
                        if (previousWindowState == WindowState.Normal)
                        {
                            mdiChild.originalDimension = new Rect(Canvas.GetLeft(mdiChild), Canvas.GetTop(mdiChild), mdiChild.ActualWidth, mdiChild.ActualHeight);
                            mdiChild.originalMinWidth = mdiChild.MinWidth;
                            mdiChild.originalMinHeight = mdiChild.MinHeight;
                        }


                        for (int freeMinimizedWindowIndex = 0; ; freeMinimizedWindowIndex++)
                        {
                            if (!minimizedWindowsIndexList.Contains(freeMinimizedWindowIndex))
                            {
                                minimizedWindowsIndexList.Add(freeMinimizedWindowIndex);
                                mdiChild.minimizedWindowIndex = freeMinimizedWindowIndex;
                                break;
                            }
                        }

                        Canvas.SetLeft(mdiChild, mdiChild.minimizedWindowIndex * 160);
                        Canvas.SetTop(mdiChild, mdiChild.Container.ActualHeight - 29);

                        mdiChild.MinWidth = 0;
                        mdiChild.MinHeight = 0;
                        mdiChild.Width = 160;
                        mdiChild.Height = 29;

                        if (mdiChild.Focused)
                            mdiChild.Container.Unfocus(mdiChild);
                    }
                    break;
                case WindowState.Maximized:
                    {
                        if (previousWindowState == WindowState.Normal)
                        {
                            mdiChild.originalDimension = new Rect(Canvas.GetLeft(mdiChild), Canvas.GetTop(mdiChild), mdiChild.ActualWidth, mdiChild.ActualHeight);
                            mdiChild.originalMinWidth = mdiChild.MinWidth;
                            mdiChild.originalMinHeight = mdiChild.MinHeight;
                        }
                        else if (previousWindowState == WindowState.Minimized)
                        {
                            minimizedWindowsIndexList.Remove(mdiChild.minimizedWindowIndex);
                        }

                        Canvas.SetLeft(mdiChild, 0);
                        Canvas.SetTop(mdiChild, 0);

                        mdiChild.MinWidth = 0;
                        mdiChild.MinHeight = 0;
                        mdiChild.Width = mdiChild.Container.ActualWidth;
                        mdiChild.Height = mdiChild.Container.ActualHeight;

                        ((ScrollViewer)mdiChild.Container.Content).HorizontalScrollBarVisibility = ScrollBarVisibility.Hidden;
                        ((ScrollViewer)mdiChild.Container.Content).VerticalScrollBarVisibility = ScrollBarVisibility.Hidden;
                    }
                    break;
            }
        }

        #endregion

        /// <summary>
        /// Set focus to the child window and brings into view.
        /// </summary>
        public new void Focus()
        {
            Container.Focus(this);
        }

        /// <summary>
        /// Manually closes the child window.
        /// </summary>
        public void Close()
        {
            if (WindowState == WindowState.Maximized)
                WindowState = WindowState.Normal;

            Container.Children.Remove(this);
        }
    }
}